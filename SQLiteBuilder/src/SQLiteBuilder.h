/*
 * Copyright 2017 Alwin Leerling <dna.leerling@gmail.com>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston,
 * MA 02110-1301, USA.
 *
 *
 */

/******************************************************************

@file SQLStatementBuilder.h Library to assist in creating SQLite ready statements

The base class SQLiteStatement is defined in sqliteacces.h

Defines the following classes:
    Utility Class:	(implemented in sqilteexpression.cpp)
        Expression		A helper class used by statement classes

    CRUD Classes:	(implemented in sqlitemanipulation.cpp)
        InsertStatement (Create)
        SelectStatement	(Retrieve)
        UpdateStatement (Update)
        DeleteStatement (Delete)

    DDF Classes:	(implemented in sqlitedefinition.cpp)
        ForeignKeyClause
        ColumnDef

        CreateTableStatement
        CreateIndexStatement
        CreateViewStatement
        CreateTriggerStatement

        DropStatement

    Transaction Class:	(implemented as templates in this file)
        TransactionStatement
*/

#ifndef SQL_STATEMENT_BUILDER_H
#define SQL_STATEMENT_BUILDER_H

#include <string>
#include <vector>
#include <utility>

#include "sqliteaccess.h"

/**
 * Template definitions
 */
template<typename T> std::string fold_left( std::vector<T> array, std::string joiner );

/**
 * Exception class for toolkit. Can become a base class for an
 * exception tree.
 */
class StatementError
{
public:
	StatementError( std::string msg ) : _msg( msg ) {};
	virtual ~StatementError() {};

	std::string details() { return std::string("*** Error occurred: ") + _msg; };

protected:
	std::string	_msg;
};

/**
 *	Class to contain and manipulate expressions
 *
 *	The Expression class is used in a variety of statements
 */
class Expression
{
public:
	Expression(                            ) : m_value( "true" ) {}
	Expression( const Expression& rhs      ) : m_value( rhs.m_value ) {}
	Expression( double double_literal      ) : m_value( std::to_string( double_literal ) ) {}
	Expression( int int_literal            ) : m_value( std::to_string( int_literal ) ) {}
	Expression( unsigned long int_literal  ) : m_value( std::to_string( int_literal ) ) {}
	Expression( unsigned short int_literal ) : m_value( std::to_string( int_literal ) ) {}
	Expression( std::string string_literal ) : m_value( string_literal ) {}
	Expression( const char * string_literal) : m_value( string_literal ) {}

	// logical operators
	Expression& operator==(const Expression& rhs);
	Expression& operator!=(const Expression& rhs);
	Expression& operator!();
	Expression& operator&&(const Expression& rhs);
	Expression& operator||(const Expression& rhs);

	// numeric operators
	Expression& operator<(const Expression& rhs);
	Expression& operator<=(const Expression& rhs);
	Expression& operator=(const Expression& rhs);
	Expression& operator>=(const Expression& rhs);
	Expression& operator>(const Expression& rhs);

	bool is_equal(const Expression& rhs) const { return m_value == rhs.m_value; }

	std::string to_sql() const { return m_value; };

private:
	std::string	m_value;
};

extern Expression EXPR_TRUE;
extern Expression EXPR_FALSE;
extern Expression EXPR_NULL;
extern Expression EXPR_TIME;
extern Expression EXPR_DATE;
extern Expression EXPR_TIMESTAMP;

/* CRUD Section */

class SelectStatement;

class SingleSource
{
public:
	SingleSource( std::string table_name, std::string database_name = "" );
	SingleSource( SelectStatement& stmt );

	SingleSource& setAlias( std::string alias_name );
	SingleSource& indexBy( std::string index_name );

	operator std::string() { return to_string(); };

protected:
	std::string	m_table_name;
	std::string	m_index_name;
	std::string	m_alias_name;
	std::string	m_select_stmt;

	std::string to_string() const;

	friend class SingleJoinSource;
};

class SingleJoinSource
{
public:
	typedef enum { INNER_JOIN, CROSS_JOIN, LEFT_JOIN, OUTER_JOIN, LEFT_OUTER_JOIN, } eJoinOperation;
	static std::vector<std::string> JoinOpStrings;

	SingleJoinSource( SingleSource& aSource, eJoinOperation operation = CROSS_JOIN );

	SingleJoinSource& AddConstraint( Expression anExpression );
	SingleJoinSource& AddConstraint( std::vector<std::string> columnNames );

	operator std::string() { return to_string(); };

protected:
	eJoinOperation				join_op;
	SingleSource				source;
	std::string					expr;
	std::vector<std::string>	column_names;

	std::string to_string() const;
};

class SelectCore
{
public:
	SelectCore( SingleSource aSingleSource );

	SelectCore& addOrderingTerm( Expression anExpression, bool isAscending = true, std::string coll_name = "" );

	SelectCore& add( SingleJoinSource newJoinSource );

	SelectCore& addColumn( std::string aColumn = "*", std::string aTable = "" );
	SelectCore& addColumn( Expression anExpression, std::string anAlias = "" );

	SelectCore& addWhere( Expression filter );
	SelectCore& addHaving( Expression filter );

	operator std::string() const { return to_string(); };

protected:
	std::vector<std::string> columns;

	std::string single_source;
	std::vector<SingleJoinSource> joinsources;

	std::vector<std::string> order_terms;
	Expression having_expr;

	Expression where_expr;

	std::string to_string() const;
};

/**
 * Builds a fetch statement
 */
class SelectStatement :  public SQLiteStatement
{
public:
	typedef enum { UNION, UNIONALL, INTERSECT, EXCEPT } eCombineOperation;
	static std::vector<std::string> CombineOpStrings;

	SelectStatement( SelectCore theCore );

	SelectStatement& add( SelectCore newCore, eCombineOperation operation );

	SelectStatement& addOrderingTerm( Expression anExpression, bool isAscending = true, std::string coll_name = "" );
	SelectStatement& add( int limit, int offset = 0 );

protected:
	SelectCore base_core;
	std::vector< std::pair<SelectCore,eCombineOperation> > additional_cores;
	std::vector<std::string> order_terms;
	std::pair<int,int> limits;

	virtual std::string to_string() const;
};

class SimpleSelectStatement : public SQLiteStatement
{
public:
	SimpleSelectStatement( std::string table_name, std::string database_name = "", std::string table_alias = "" );

	SimpleSelectStatement& addColumn( Expression anExpression, std::string anAlias = "" );

	SimpleSelectStatement& addWhere( Expression filter );

	SimpleSelectStatement& addGroup( Expression group_expr );
	SimpleSelectStatement& addHaving( Expression filter );

	SimpleSelectStatement& addOrderingTerm( Expression anExpression, bool isAscending = true, std::string coll_name = "" );
	SimpleSelectStatement& addLimit( int limit, int offset = 0 );

private:
	std::string	m_table_name;
	std::string	m_index_name;
	std::string	m_alias_name;

	std::vector<std::string> columns;

	Expression where_expr;
	std::vector<std::string> group_terms;
	Expression having_expr;

	std::vector<std::string> ordering_terms;
	std::pair<int,int> limits;

	virtual std::string to_string() const;
};

enum  eConflictResolution
{
	ABORT,
	ROLLBACK,
	REPLACE,
	FAIL,
	IGNORE
};

/**
 *  Builds an insert statement
 */
class InsertStatement : public SQLiteStatement
{
public:
	InsertStatement( std::string table_name, std::string database_name = "" );

	InsertStatement& addAssignment( std::string column_name, Expression value );
	InsertStatement& setConflictResolution( eConflictResolution resolution );
	InsertStatement& setSelectStatement( SelectCore stmt );

protected:
	std::string m_table_name;
	std::vector<std::string> m_column_names;
	std::vector<std::string> m_column_values;
	std::string m_select_core;
	eConflictResolution m_resolution;

	std::string to_string() const override;
};

/**
 *  Builds an update statement
 */
class UpdateStatement : public SQLiteStatement
{
public:
	UpdateStatement( std::string table_name, std::string database_name = "" );

	UpdateStatement& addAssignment( std::string column_name, Expression value );
	UpdateStatement& setConflictResolution( eConflictResolution resolution );
	UpdateStatement& indexBy( std::string index_name );
	UpdateStatement& setCondition( Expression condition );

protected:
	std::string m_table_name;
	std::vector<std::string> m_assignments;
	std::string m_index_name;
	std::string m_condition;
	eConflictResolution m_resolution;

	std::string to_string() const override;
};

/**
 *  Builds a delete statement
 */
class DeleteStatement : public SQLiteStatement
{
public:
	DeleteStatement( std::string table_name, std::string database_name = "" );

	DeleteStatement& indexBy( std::string index_name );
	DeleteStatement& setCondition( Expression condition );

protected:
	std::string	m_table_name;
	std::string	m_index_name;
	std::string	m_condition;

	std::string to_string() const override;
};

/*
	DDF Section
 */
/**
	\TODO Finish implementation
 */
class ForeignKeyClause
{
public:
	ForeignKeyClause();
	virtual ~ForeignKeyClause();

	operator std::string();
};

/**
 *  Represents a column to be added to a new table
 */
class ColumnDef
{
public:
	ColumnDef(std::string name, std::string type, int fieldSize = 0);

	typedef enum { NONE, ROLLBACK, ABORT, FAIL, IGNORE, REPLACE } eConflictResolutionType;

	ColumnDef& addCheckConstraint( Expression checkExpr, std::string constraintName = "" );
	ColumnDef& addCollateConstraint( std::string collationName, std::string constraintName = "" );
	ColumnDef& addDefaultConstraint( double arg, std::string constraintName = "" );
	ColumnDef& addDefaultConstraint( Expression arg, std::string constraintName = "" );
	ColumnDef& addDefaultConstraint( int arg, std::string constraintName = "" );
	ColumnDef& addForeignConstraint( ForeignKeyClause& clause, std::string constraintName = "" );
	ColumnDef& addNotNullConstraint( eConflictResolutionType resolution = NONE, std::string constraintName = "" );
	ColumnDef& addPrimaryKeyConstraint( int autoIncrement = 0, int descending = 0, eConflictResolutionType resolution = NONE, std::string constraintName = "" );
	ColumnDef& addUniqueConstraint( eConflictResolutionType resolution = NONE, std::string constraintName = "" );

	ColumnDef& addType(std::string rhs);

	operator std::string();

protected:
	std::vector<std::string>	m_constraints;
	std::vector<std::string>	m_type_names;
	std::string	m_name;
	int	m_field_size;

	std::string getConstraintName(std::string constraint_name);
	std::string getConstraints();
	std::string getFieldSize();
	std::string getResolution(eConflictResolutionType resolution);
	std::string getTypeNames();
};

/**
 * Builds a table creation statement
 */
class CreateTableStatement : public SQLiteStatement
{
public:
	CreateTableStatement( std::string table_name, std::string database_name = "");
	virtual ~CreateTableStatement();

	typedef enum { ROLLBACK, ABORT, FAIL, IGNORE, REPLACE } eConflictClauseType;

	ColumnDef& addColumn( std::string name, std::string type, int field_size = 0 );
	ColumnDef& lastColumn();

	CreateTableStatement& setTempory( int tempory );
	CreateTableStatement& setOverwrite( int overwrite );
	CreateTableStatement& setSelectStatement( SelectStatement& stmt );

	CreateTableStatement& addPrimaryKeyConstraint( eConflictClauseType resolution_type );
	CreateTableStatement& addPrimaryKeyConstraint( std::string column_name, std::string collation_name, int is_desc );
	CreateTableStatement& addUniqueConstraint( eConflictClauseType resolution_type );
	CreateTableStatement& addUniqueConstraint( std::string column_name, std::string collation_name, int is_desc );
	CreateTableStatement& addForeignKeyConstraint( ForeignKeyClause& clause );
	CreateTableStatement& addForeignKeyConstraint( std::string column_name );
	CreateTableStatement& addCheckConstraint( Expression check_constraint );

	CreateTableStatement& addPrimaryKeyConstraintName( std::string constraint_name );
	CreateTableStatement& addUniqueConstraintName( std::string constraint_name );
	CreateTableStatement& addForeignKeyConstraintName( std::string constraint_name );
	CreateTableStatement& addCheckConstraintName( std::string constraint_name );

protected:
	std::vector<ColumnDef>	 m_columns;
	std::vector<std::string> m_primarykey_constraints;
	std::vector<std::string> m_unique_constraints;
	std::vector<std::string> m_foreignkey_constraints;
	std::string	             m_select_stmt;
	std::string	             m_table_name;
	std::string	             m_overwrite;
	std::string	             m_tempory;
	std::string	             m_primary_key_constraint_name;
	std::string	             m_primary_key_conflict_clause;
	std::string	             m_unique_constraint_name;
	std::string	             m_unique_conflict_clause;
	std::string	             m_foreignkey_constraint_name;
	std::string	             m_foreignkey_conflict_clause;
	std::string	             m_check_constraint;
	std::string	             m_check_constraint_name;

	virtual std::string to_string() const;
};

/**
 * Builds an index creation statement
 */
class CreateIndexStatement : public SQLiteStatement
{
public:
	CreateIndexStatement( std::string index_name, std::string table_name, std::string database_name = "" );
	virtual ~CreateIndexStatement() {};

	CreateIndexStatement& setUnique( bool on );
	CreateIndexStatement& setOverwrite( bool overwrite );
	CreateIndexStatement& addColumn( std::string name, std::string collation_name = "", bool is_desc = false );

protected:
	std::vector<std::string> m_indexed_columns;
	std::string	             m_index_name;
	std::string	             m_table_name;
	std::string	             m_overwrite;
	std::string	             m_unique;

	virtual std::string to_string() const;
};

/**
 * Builds a view creation statement
 */
class CreateViewStatement : public SQLiteStatement
{
public:
	CreateViewStatement( std::string view_name, SelectStatement& select, std::string database_name = "");
	virtual ~CreateViewStatement() {};

	CreateViewStatement& setOverwrite(int overwrite);
	CreateViewStatement& setTempory(int tempory);

protected:
	std::string	m_view_name;
	std::string	m_select;
	std::string	m_overwrite;
	std::string	m_tempory;

	virtual std::string to_string() const;
};

/**
 * Builds a trigger creation statement
 */
class CreateTriggerStatement : public SQLiteStatement
{
public:
	typedef enum {
		DELETE,
		INSERT,
		UPDATE
	} eTriggerSignals;

	typedef enum {
		BEFORE,
		AFTER,
		INSTEAD_OF,
	} eWhenTypes;

	CreateTriggerStatement( std::string trigger_name, eTriggerSignals trigger_on, std::string table_name, std::string database_name = "");
	virtual ~CreateTriggerStatement();

	CreateTriggerStatement& addStatement(SQLiteStatement& stmt);
	CreateTriggerStatement& addUpdateColumn(std::string column_name);

	CreateTriggerStatement& setCondition(Expression condition);
	CreateTriggerStatement& setOverwrite(int overwrite);
	CreateTriggerStatement& setTempory(int tempory);
	CreateTriggerStatement& setWhen(eWhenTypes type);

protected:
	std::vector<std::string>	m_column_names;
	std::vector<std::string>	m_statements;

	std::string	m_trigger_name;
	std::string	m_table_name;
	std::string	m_condition;
	std::string	m_trigger_signal;
	std::string	m_when;
	std::string	m_overwrite;
	std::string	m_tempory;

	virtual std::string to_string() const;
};

/**
 *	Create a drop sql statement to remove objects from the database
 */
struct DropTable { std::string get_type() const { return "TABLE "; }; };
struct DropIndex { std::string get_type() const { return "INDEX "; }; };
struct DropView { std::string get_type() const { return "VIEW "; }; };
struct DropTrigger { std::string get_type() const { return "TRIGGER "; }; };

/**
 * SQLite drop statement builder class
 *
 * This (template) class uses the above defined traits
 * to create all types of drop statements
 */
template <typename DropTraits>
class DropStatement : public SQLiteStatement, public DropTraits
{
public:
	DropStatement( std::string name, bool only_existing = true, std::string database_name = "");

protected:
	virtual std::string to_string() const;

private:
	std::string	m_object_name;
	bool m_only_existing;
};

typedef DropStatement<DropTable>   DropTableStatement;
typedef DropStatement<DropIndex>   DropIndexStatement;
typedef DropStatement<DropView>    DropViewStatement;
typedef DropStatement<DropTrigger> DropTriggerStatement;

/**
 * Creates all variants of transaction statements
 */

struct BeginTrans { std::string get_string() const { return std::string("BEGIN TRANSACTION;"); }; };
struct DeferedTrans { std::string get_string() const { return std::string("BEGIN DEFERED TRANSACTION;"); }; };
struct ImmediateTrans { std::string get_string() const { return std::string("BEGIN IMMEDIATE TRANSACTION;"); }; };
struct ExclusiveTrans { std::string get_string() const { return std::string("BEGIN EXCLUSIVE TRANSACTION;"); }; };
struct CommitTrans { std::string get_string() const { return std::string("COMMIT TRANSACTION;"); }; };

struct SetSavepointTrans
{
	void set_savepoint_name( std::string name ) { m_savepoint_name = name; };

	std::string get_string() const
	{
		if( m_savepoint_name.empty() )
			throw StatementError( "No Savepoint name defined");

		return std::string( "SAVEPOINT " ) + m_savepoint_name + ';';
	};

	std::string m_savepoint_name;
};

struct UnsetSavepointTrans
{
	void set_savepoint_name( std::string name ) { m_savepoint_name = name; };

	std::string get_string() const
	{
		if( m_savepoint_name.empty() )
			throw StatementError( "No Savepoint name defined");

		return std::string( "RELEASE " ) + m_savepoint_name + ';';
	};

	std::string m_savepoint_name;
};

struct RollbackTrans
{
	void set_savepoint_name( std::string name ) { m_savepoint_name = name; };

	std::string get_string() const
	{
		std::string statement("ROLLBACK TRANSACTION");
		if( !m_savepoint_name.empty() )
			statement +=  std::string(" TO ") + m_savepoint_name;

		statement += ';';

		return statement;
	};

	std::string m_savepoint_name;
};

/**
 * SQLite transaction statement builder class
 *
 * This (template) class uses the above defined traits
 * to create all types of transaction statements
 */
template <typename TransactionTraits>
class TransactionStatement : public SQLiteStatement, public TransactionTraits
{
public:
	TransactionStatement() : SQLiteStatement(), TransactionTraits( ) { };
	virtual ~TransactionStatement() {};

	TransactionStatement& set_savepoint_name( std::string name ) { TransactionTraits::set_savepoint_name( name ); return *this; }

protected:
	virtual std::string to_string() const
		{ return TransactionTraits::get_string(); }
};

/// convenient typedefs

typedef TransactionStatement<BeginTrans> 		BeginTransactionStatement;
typedef TransactionStatement<DeferedTrans> 		DeferedTransactionStatement;
typedef TransactionStatement<ImmediateTrans> 	ImmediateTransactionStatement;
typedef TransactionStatement<ExclusiveTrans> 	ExclusiveTransactionStatement;
typedef TransactionStatement<CommitTrans> 		CommitTransactionStatement;
typedef TransactionStatement<SetSavepointTrans> SavepointTransactionStatement;
typedef TransactionStatement<UnsetSavepointTrans> ReleasepointTransactionStatement;
typedef TransactionStatement<RollbackTrans> 	RollbackTransactionStatement;

#endif
