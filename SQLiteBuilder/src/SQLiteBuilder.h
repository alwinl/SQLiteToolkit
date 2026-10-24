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

#pragma once

#include <string>
#include <vector>
#include <utility>
#include <unordered_map>

#include "sqliteaccess.h"
#include <numeric>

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

	operator std::string() { return to_sql(); };

protected:
	std::string	m_table_name;
	std::string	m_index_name;
	std::string	m_alias_name;
	std::string	m_select_stmt;

	std::string to_sql() const;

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

	operator std::string() { return to_sql(); };

protected:
	eJoinOperation				join_op;
	SingleSource				source;
	std::string					expr;
	std::vector<std::string>	column_names;

	std::string to_sql() const;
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

	operator std::string() const { return to_sql(); };

protected:
	std::vector<std::string> columns;

	std::string single_source;
	std::vector<SingleJoinSource> joinsources;

	std::vector<std::string> order_terms;
	Expression having_expr;

	Expression where_expr;

	std::string to_sql() const;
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

	virtual std::string to_sql() const;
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

	virtual std::string to_sql() const;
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

	std::string to_sql() const override;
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

	std::string to_sql() const override;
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

	std::string to_sql() const override;
};

/*
	DDF Section
 */
/**
	\TODO Finish implementation
 */
class SQLiteTypes
{
public:
	enum class StorageTypes { NONE, INTEGER, TEXT, BLOB, REAL, NUMERIC };

	SQLiteTypes( StorageTypes type ) : storage_type( type ) {}

	std::string get_sql() const { return sql.at( storage_type ); }

private:
	StorageTypes storage_type;

	std::unordered_map<StorageTypes, std::string> sql {
		{ StorageTypes::NONE, "" },
		{ StorageTypes::INTEGER, "integer" },
		{ StorageTypes::TEXT, "text" },
		{ StorageTypes::BLOB, "blob" },
		{ StorageTypes::REAL, "real" },
		{ StorageTypes::NUMERIC, "numeric" }
	};
};

class ConflictClause
{
public:
	enum class ResolutionType { NONE, ROLLBACK, ABORT, FAIL, IGNORE, REPLACE };

	ConflictClause( ResolutionType type ) : res_type( type ) {}

	std::string get_sql() const { return sql.at( res_type ); }

private:
	ResolutionType res_type;

	std::unordered_map<ResolutionType, std::string> sql {
		{ ResolutionType::NONE, "" },
		{ ResolutionType::ROLLBACK, " on conflict rollback" },
		{ ResolutionType::ABORT, "" },
		{ ResolutionType::FAIL, " on conflict fail" },
		{ ResolutionType::IGNORE, " on conflict ignore" },
		{ ResolutionType::REPLACE, " on conflict replace" }
	};
};

class IndexedColumn
{
public:
	IndexedColumn( Expression expression ) : m_expression( expression ) {
		if( expression.to_sql().empty() )
			 throw StatementError( "Cannot create a named indexed column without a name" );
	}

	IndexedColumn& setCollation( std::string name ) { m_collation = name; return *this; }
	IndexedColumn& setDescending( bool on ) { m_descending = on; return *this; }

	std::string get_sql() const
	{
		std::string ret = m_expression.to_sql();

		if( ! m_collation.empty() ) ret += " collate " + m_collation;
		if( m_descending ) ret += " desc";

		return ret;
	}

private:
	Expression m_expression;
	std::string m_collation;
	bool m_descending = false;
};

class ConstraintBase
{
public:
	virtual ~ConstraintBase()  = default;

	enum class ConstraintTypes { PRIMARY, NOTNULL, UNIQUE, CHECK, DEFAULT, COLLATE, FOREIGN, GENERATED };

	virtual ConstraintTypes get_type() const = 0;

	std::string get_sql() const { return ( !m_name.empty() ? "constraint " + m_name + " " + to_sql() : to_sql() ); }

protected:
	ConstraintBase( std::string name = "" ) : m_name( name ) {}

	std::string m_name;

	virtual std::string to_sql() const = 0;
};

class PrimaryConstraint : public ConstraintBase
{
public:
	PrimaryConstraint( Expression expr, std::string name = "" ) : ConstraintBase(name), expr(expr) {}

	// UniqueConstraint& setConflictClause( ConflictClause::ResolutionType type ) { m_conflict_clause = ConflictClause(type); return *this; };

	ConstraintTypes get_type() const { return ConstraintTypes::PRIMARY; }

private:
	Expression expr;
	// IndexedColumn
	// std::optional<ConflictClause> m_conflict_clause = std::nullopt;

	std::string to_sql() const override	{ return "check (" + expr.to_sql() + ")"; };
};

class NotNullConstraint : public ConstraintBase
{
public:
	NotNullConstraint( Expression expr, std::string name = "" ) : ConstraintBase(name), expr(expr) {}

	ConstraintTypes get_type() const { return ConstraintTypes::NOTNULL; }

private:
	Expression expr;

	std::string to_sql() const override	{ return "check (" + expr.to_sql() + ")"; };
};

class UniqueConstraint : public ConstraintBase
{
public:
	UniqueConstraint( Expression expr, std::string name = "" ) : ConstraintBase(name), expr(expr) {}

	// UniqueConstraint& setConflictClause( ConflictClause::ResolutionType type ) { m_conflict_clause = ConflictClause(type); return *this; };
	ConstraintTypes get_type() const { return ConstraintTypes::UNIQUE; }

private:
	Expression expr;
	// IndexedColumn
	// std::optional<ConflictClause> m_conflict_clause = std::nullopt;

	std::string to_sql() const override	{ return "check (" + expr.to_sql() + ")"; };
};

class CheckConstraint : public ConstraintBase
{
public:
	CheckConstraint( Expression expr, std::string name = "" ) : ConstraintBase(name), expr(expr) {}

	ConstraintTypes get_type() const { return ConstraintTypes::CHECK; }

private:
	Expression expr;

	std::string to_sql() const override	{ return "check (" + expr.to_sql() + ")"; };
};

class DefaultConstraint : public ConstraintBase
{
public:
	DefaultConstraint( Expression expr, std::string name = "" ) : ConstraintBase(name), expr(expr) {}

	ConstraintTypes get_type() const { return ConstraintTypes::DEFAULT; }

private:
	Expression expr;

	std::string to_sql() const override	{ return "default (" + expr.to_sql() + ")"; };
};

class CollateConstraint : public ConstraintBase
{
public:
	CollateConstraint( std::string collate_name, std::string name = "" ) : ConstraintBase(name), m_collate_name(collate_name) {}

	ConstraintTypes get_type() const { return ConstraintTypes::COLLATE; }

private:
	std::string m_collate_name;

	std::string to_sql() const override	{ return "collate (" + m_collate_name + ")"; };
};

class ForeignConstraint : public ConstraintBase
{
public:
	ForeignConstraint( std::string foreign_name, std::string name = "" ) : ConstraintBase(name), m_foreign_name(foreign_name) {}

	ForeignConstraint& add_column( std::string name ) { m_column_names.push_back( name); return *this; }

	ConstraintTypes get_type() const { return ConstraintTypes::FOREIGN; }

private:
	std::string m_foreign_name;
	std::vector<std::string> m_column_names;

	std::string to_sql() const override	{

		auto fold = []( std::string init, std::string element ) { return std::move(init) + " " + element; };

		std::string type_sql = std::accumulate( std::next(m_column_names.begin()), m_column_names.end(), m_column_names[0], fold );
		return "references m_foreign_name ("
				+  std::accumulate( std::next(m_column_names.begin()), m_column_names.end(), m_column_names[0], fold )
				+ ")";
	}
};

class GneratedConstraint : public ConstraintBase
{
public:
	GneratedConstraint( Expression expr, std::string name = "" ) : ConstraintBase(name), expr(expr) {}

	ConstraintTypes get_type() const { return ConstraintTypes::GENERATED; }

private:
	Expression expr;

	std::string to_sql() const override	{ return "check (" + expr.to_sql() + ")"; };
};

/**
 *  Represents a column to be added to a new table
 */
class ColumnDef
{
public:
	ColumnDef( std::string name, SQLiteTypes type = SQLiteTypes::StorageTypes::NONE ) : m_name( name ), m_type(type) { }

	ColumnDef& add_constraint( std::unique_ptr<ConstraintBase> constraint ) { m_constraints.emplace_back( std::move( constraint ) ); return *this; }

	std::string get_sql() const
	{
		if( m_name.empty() )
			throw StatementError( "error invalid column" );

		std::string sql = m_name + " " + m_type.get_sql();

		if( ! m_constraints.empty() )
			sql += std::accumulate( std::next( m_constraints.begin() ), m_constraints.end(), m_constraints[0].get()->get_sql(),
					[]( std::string init, const std::unique_ptr<ConstraintBase>& constraint )
						{ return std::move( init ) + constraint.get()->get_sql(); }
			);

		return sql;
	};

protected:
	std::string	m_name;
	SQLiteTypes m_type = SQLiteTypes::StorageTypes::NONE;
	std::vector< std::unique_ptr<ConstraintBase> > m_constraints;
};


class TableConstraint
{
public:
	enum class Type { PRIMARY, UNIQUE, CHECK, FOREIGN };

	// Factory constructors
	static TableConstraint primary( IndexedColumn column, ConflictClause::ResolutionType conflict_clause = ConflictClause::ResolutionType::ABORT, std::string name = "" )
	{
		TableConstraint constraint( name, Type::PRIMARY, conflict_clause );
		constraint.m_indexed_columns.push_back( column );
		return constraint;
	}

	static TableConstraint unique( IndexedColumn column, ConflictClause::ResolutionType conflict_clause = ConflictClause::ResolutionType::ABORT, std::string name = "" )
	{
		TableConstraint constraint( name, Type::UNIQUE, conflict_clause );
		constraint.m_indexed_columns.push_back( column );
		return constraint;
	}

	static TableConstraint check( Expression expression, std::string name = "" )
	{
		TableConstraint constraint( name, Type::CHECK, ConflictClause::ResolutionType::NONE );
		constraint.expression = expression;
		return constraint;
	}

	static TableConstraint foreign_key( std::string column, std::string name = "" )
	{
		TableConstraint constraint( name, Type::FOREIGN, ConflictClause::ResolutionType::NONE );
		constraint.column_names.push_back( column );
		return constraint;
	}

	TableConstraint& set_primary_autoinc( bool on ) { is_auto_increment = on; return *this; }
	TableConstraint& add_indexed_column( IndexedColumn column ) { m_indexed_columns.push_back( column ); return *this; }
	TableConstraint& add_column_name( std::string column ) { column_names.push_back( column ); return *this; }

	std::string get_sql() const;

private:
	std::string name;
	Type type;

	Expression expression;
	std::vector<std::string> column_names;
	std::vector<IndexedColumn> m_indexed_columns;
	ConflictClause conflict_clause;
	bool is_auto_increment = false;


	TableConstraint( std::string name, TableConstraint::Type type, ConflictClause::ResolutionType resolution_type )
		: name(name), type( type ), conflict_clause( resolution_type) { }
};

/**
 * Builds a table creation statement
 */
class CreateTableStatement : public SQLiteStatement
{
public:
	CreateTableStatement( std::string table_name, std::string schema_name = "");

	CreateTableStatement& setTempory( bool tempory ) { m_is_temp_db = tempory; return *this; }
	CreateTableStatement& setOverwrite( bool overwrite ) { m_is_overwrite = overwrite; return *this; }

	CreateTableStatement& addColumn( ColumnDef column ) { m_columns.emplace_back( std::move( column ) ); return *this; }
	CreateTableStatement& setSelectStatement( SelectStatement& stmt ) { m_select_stmt = stmt; return *this; }

	CreateTableStatement& addConstraint( TableConstraint constraint ) { m_constraints.emplace_back( std::move( constraint) ); return *this; }

protected:
	std::string m_table_name;
	std::string m_schema_name;
	bool m_is_temp_db = false;
	bool m_is_overwrite = true;

	std::vector<ColumnDef>	 m_columns;
	std::optional<SelectStatement> m_select_stmt = std::nullopt;

	std::vector< TableConstraint > m_constraints;

	std::string to_sql() const override;
};

/**
 * Builds an index creation statement
 */
class CreateIndexStatement : public SQLiteStatement
{
public:
	CreateIndexStatement( std::string index_name, std::string table_name, std::string schema_name = "" );

	CreateIndexStatement& setTempory( bool tempory ) { m_is_temp_db = tempory; return *this; }
	CreateIndexStatement& setOverwrite( bool overwrite ) { m_is_overwrite = overwrite; return *this; };

	CreateIndexStatement& setUnique( bool on ) { m_unique = on; return *this; };
	CreateIndexStatement& addColumn( const IndexedColumn& column ) { m_indexed_columns.emplace_back( std::move( column ) ); return *this; };
	CreateIndexStatement& setWhere( Expression expr ) { m_where = expr; return *this; };

protected:
	std::string m_index_name;
	std::string m_schema_name;
	bool m_is_temp_db = false;
	bool m_is_overwrite = true;
	bool m_unique;
	std::string m_table_name;
	std::vector<IndexedColumn> m_indexed_columns;
	Expression m_where;

	virtual std::string to_sql() const;
};

/**
 * Builds a view creation statement
 */
class CreateViewStatement : public SQLiteStatement
{
public:
	CreateViewStatement( std::string view_name, const SelectStatement& select, std::string schema_name = "");

	CreateViewStatement& setOverwrite(int overwrite) { m_is_overwrite = overwrite; return *this; };
	CreateViewStatement& setTempory(int tempory) { m_is_temp_db = tempory; return *this; };

protected:
	std::string m_view_name;
	std::string m_schema_name;
	bool m_is_temp_db = false;
	bool m_is_overwrite = true;
	SelectStatement m_select_stmt;

	std::string to_sql() const override;
};

/**
 * Builds a trigger creation statement
 */
class CreateTriggerStatement : public SQLiteStatement
{
public:
	enum class eTriggerSignals { DELETE, INSERT, UPDATE };

	enum class eWhenTypes { BEFORE, AFTER, INSTEAD_OF };

	CreateTriggerStatement( std::string trigger_name, eTriggerSignals signal, std::string table_name, std::string schema_name = "" );

	CreateTriggerStatement& setOverwrite(int overwrite) { m_is_overwrite = overwrite; return *this; };
	CreateTriggerStatement& setTempory(int tempory) { m_is_temp_db = tempory; return *this; };

	CreateTriggerStatement& setWhen(eWhenTypes type) { m_when = type; return *this; };
	CreateTriggerStatement& addUpdateColumn(std::string column_name)
	{
		if( m_signal != eTriggerSignals::UPDATE )
			throw StatementError( "Can only add columns to an update trigger" );

		m_column_names.emplace_back( std::move( column_name ) );
		return *this;
	};

	CreateTriggerStatement& addStatement( std::unique_ptr<SQLiteStatement> stmt) { m_statements.emplace_back( std::move(stmt) ); return *this; }

	CreateTriggerStatement& setCondition(Expression expression) { if( !expression.is_equal( EXPR_TRUE ) ) m_condition = expression; return *this; }

protected:
	std::string m_trigger_name;
	std::string m_schema_name;
	bool m_is_temp_db = false;
	bool m_is_overwrite = true;

	eWhenTypes m_when = eWhenTypes::BEFORE;
	eTriggerSignals m_signal;
	std::vector<std::string> m_column_names;
	std::string m_table_name;
	Expression m_condition = EXPR_TRUE;
	std::vector<std::unique_ptr<SQLiteStatement>> m_statements;

	std::unordered_map<eWhenTypes,std::string> whentype_strings = {
		{ eWhenTypes::BEFORE, "" },
		{ eWhenTypes::AFTER, " after" },
		{ eWhenTypes::INSTEAD_OF, " instead of" }
	};

	std::unordered_map<eTriggerSignals,std::string> signal_strings = {
		{ eTriggerSignals::DELETE, " delete " },
		{ eTriggerSignals::INSERT, " insert " },
		{ eTriggerSignals::UPDATE, " update " }
	};

	std::string to_sql() const override;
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
	DropStatement( std::string name, bool only_existing = true, std::string schema_name = "") : SQLiteStatement(), m_name(name), m_schema(schema_name), m_only_existing( only_existing )
	{
		if( name.empty() )
			throw StatementError( "No drop object name defined" );
	}


protected:
	std::string to_sql() const override
	{
		std::string ret = "DROP " + DropTraits::get_type();

		if( m_only_existing )
			ret += "IF EXISTS ";

		if( !m_schema.empty() )
			ret += m_schema + ".";

		return ret + m_name + ';';
	}


private:
	std::string	m_name;
	std::string	m_schema;
	bool m_only_existing;
};

typedef DropStatement<DropTable>   DropTableStatement;
typedef DropStatement<DropIndex>   DropIndexStatement;
typedef DropStatement<DropView>    DropViewStatement;
typedef DropStatement<DropTrigger> DropTriggerStatement;

/**
 * Creates all variants of transaction statements
 */

struct BeginTrans { std::string get_traits_sql() const { return std::string("BEGIN TRANSACTION;"); }; };
struct DeferedTrans { std::string get_traits_sql() const { return std::string("BEGIN DEFERED TRANSACTION;"); }; };
struct ImmediateTrans { std::string get_traits_sql() const { return std::string("BEGIN IMMEDIATE TRANSACTION;"); }; };
struct ExclusiveTrans { std::string get_traits_sql() const { return std::string("BEGIN EXCLUSIVE TRANSACTION;"); }; };
struct CommitTrans { std::string get_traits_sql() const { return std::string("COMMIT TRANSACTION;"); }; };

struct SetSavepointTrans
{
	void set_savepoint_name( std::string name ) { m_savepoint_name = name; };

	std::string get_traits_sql() const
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

	std::string get_traits_sql() const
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

	std::string get_traits_sql() const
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

	TransactionStatement& set_savepoint_name( std::string name ) { TransactionTraits::set_savepoint_name( name ); return *this; }

protected:
	std::string to_sql() const override { return TransactionTraits::get_traits_sql(); }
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
