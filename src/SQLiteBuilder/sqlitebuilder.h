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
    Utility Class:	(implemented in sqilteexpression.cc)
		StatementError
		SQLiteTypes		this and ConflictClause need to be simple functions
		ConflictClause
		eConflictResolution	(needs to go)
        Expression		A helper class used by statement classes

    CRUD Classes:	(implemented in sqlitequery.cc)

		SingleSource
		SingleJoinSource
		SelectCore
        SelectStatement
		SimpleSelectStatement		(too many classes for select)

        InsertStatement (Create)	(implemented in sqliteaction.cc)
        UpdateStatement (Update)
        DeleteStatement (Delete)

    DDF Classes:	(implemented in sqlitedefinition.cc)
        IndexedColumn
		ColumnConstraint
        ColumnDef
		TableConstraint

        CreateTableStatement
        CreateIndexStatement
        CreateViewStatement
        CreateTriggerStatement

        DropStatement		( template selection)

    Transaction Class:	(implemented in sqlitedefinition.cc)
        TransactionStatement
*/

#pragma once

#include <string>
#include <vector>
#include <utility>
#include <unordered_map>
#include <numeric>

#include "sqliteaccess.h"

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
	enum class ResolutionType { RT_NONE, RT_ROLLBACK, RT_ABORT, RT_FAIL, RT_IGNORE, RT_REPLACE };

	ConflictClause( ResolutionType type ) : res_type( type ) {}

	std::string get_sql() const { return sql.at( res_type ); }

private:
	ResolutionType res_type;

	std::unordered_map<ResolutionType, std::string> sql {
		{ ResolutionType::RT_NONE, "" },
		{ ResolutionType::RT_ROLLBACK, " on conflict rollback" },
		{ ResolutionType::RT_ABORT, "" },
		{ ResolutionType::RT_FAIL, " on conflict fail" },
		{ ResolutionType::RT_IGNORE, " on conflict ignore" },
		{ ResolutionType::RT_REPLACE, " on conflict replace" }
	};
};

enum  eConflictResolution
{
	CR_ABORT,
	CR_ROLLBACK,
	CR_REPLACE,
	CR_FAIL,
	CR_IGNORE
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

// class SelectStatement;

// class SingleSource
// {
// public:
// 	SingleSource( std::string table_name, std::string schema_name = "" );
// 	SingleSource( SelectStatement& stmt );

// 	SingleSource& setAlias( std::string alias ) { m_alias = alias; return *this; };


// 	SingleSource& indexBy( std::string index_name );

// 	operator std::string() { return to_sql(); };

// protected:
// 	std::string	m_table_name;
// 	std::string m_schema_name;
// 	std::string	m_alias;

// 	std::string	m_index_name;
// 	std::string	m_select_stmt;

// 	std::string to_sql() const;

// 	friend class SingleJoinSource;
// };

// class SingleJoinSource
// {
// public:
// 	typedef enum { INNER_JOIN, CROSS_JOIN, LEFT_JOIN, OUTER_JOIN, LEFT_OUTER_JOIN, } eJoinOperation;
// 	static std::vector<std::string> JoinOpStrings;

// 	SingleJoinSource( SingleSource& aSource, eJoinOperation operation = CROSS_JOIN );

// 	SingleJoinSource& AddConstraint( Expression anExpression );
// 	SingleJoinSource& AddConstraint( std::vector<std::string> columnNames );

// 	std::string get_sql() const { return to_sql(); }
// 	operator std::string() { return to_sql(); };

// protected:
// 	eJoinOperation				join_op;
// 	SingleSource				source;
// 	std::string					expr;
// 	std::vector<std::string>	column_names;

// 	std::string to_sql() const;
// };

// class SelectCore
// {
// public:
// 	SelectCore( SingleSource aSingleSource );

// 	SelectCore& addOrderingTerm( Expression anExpression, bool isAscending = true, std::string coll_name = "" );

// 	SelectCore& add( SingleJoinSource newJoinSource );

// 	SelectCore& addColumn( std::string aColumn = "*", std::string aTable = "" );
// 	SelectCore& addColumn( Expression anExpression, std::string anAlias = "" );

// 	SelectCore& addWhere( Expression filter );
// 	SelectCore& addHaving( Expression filter );

// 	operator std::string() const { return to_sql(); };

// protected:
// 	std::vector<std::string> columns;

// 	std::string single_source;
// 	std::vector<SingleJoinSource> joinsources;

// 	std::vector<std::string> order_terms;
// 	Expression having_expr;

// 	Expression where_expr;

// 	std::string to_sql() const;
// };

class ResultColumn
{
public:
	ResultColumn( const std::string& table_name = "" ) : m_table_name( table_name ) {}
	ResultColumn( const Expression& expression, const std::string& alias ) : m_expression(expression), m_alias( alias ) {}

	std::string get_sql() const {

		std::string ret;

		if( m_expression.has_value() ) {
			ret += m_expression->to_sql();
			if( !m_alias.empty() )
				ret += " AS " + m_alias;
		} else {
			if( !m_table_name.empty() )
				ret += m_table_name + '.';
			ret += '*';
		}
		return ret;
	}

private:
	std::optional<Expression> m_expression;
	std::string m_alias;
	std::string m_table_name;
};

class FromSource
{
public:
	FromSource( std::string table_name, std::string schema_name = "", std::string alias = "", std::string index = "" )
		: m_table_name(table_name), m_schema_name(schema_name), m_alias( alias ), m_index_name( index )
	{
		if( m_table_name.empty() )
			throw StatementError( "From source invalid without table name" );

		if( m_table_name.substr(0, 7) == "sqlite_" )
			throw StatementError( "table name is not allowed to start with \"sqlite_\"" );

		// We are not suppporting attached databases yet, so schema_name is only allowed to be "temp"
		// or "main". No schema name means main database.
		if( !schema_name.empty() && schema_name != "main" && schema_name != "temp" )
			throw StatementError( "Attached databases are currently not supported" );
	};

	FromSource& setAlias( std::string alias ) { m_alias = alias; return *this; };
	FromSource& setIndexName( std::string index ) { m_index_name = index; return *this; };

	std::string get_sql() const
	{
		std::string ret;

		if( !m_schema_name.empty() )
			ret += m_schema_name + ".";

		ret += m_table_name;
		if( !m_alias.empty() )
			ret += " AS " + m_alias;

		if( !m_index_name.empty() )
			ret += " INDEXED BY " + m_index_name;

		return ret;
	}

private:
	std::string m_table_name;
	std::string m_schema_name;
	std::string m_alias;
	std::string m_index_name;
};

/**
 * Builds a fetch statement
 */
class SelectStatement :  public SQLiteStatement
{
public:
	SelectStatement( std::string table_name, std::string schema_name = "", std::string alias = "", std::string index = "" )
		:SQLiteStatement()
	{
		from_sources.emplace_back( FromSource(table_name, schema_name, alias, index ) );
	}

	SelectStatement& add_column( const ResultColumn& column ) { result_columns.push_back( column ); return *this; }
	// SelectStatement& add_join( const FromSource& column ) { result_columns.push_back( column ); return *this; }

	// typedef enum { UNION, UNIONALL, INTERSECT, EXCEPT } eCombineOperation;
	// static std::vector<std::string> CombineOpStrings;

	// SelectStatement( SelectCore theCore );

	// SelectStatement& add( SelectCore newCore, eCombineOperation operation );

	// SelectStatement& addOrderingTerm( Expression anExpression, bool isAscending = true, std::string coll_name = "" );
	// SelectStatement& add( int limit, int offset = 0 );

protected:
	// SelectCore base_core;
	// std::vector< std::pair<SelectCore,eCombineOperation> > additional_cores;
	// std::vector<std::string> order_terms;
	// std::pair<int,int> limits;

	std::vector<ResultColumn> result_columns;
	bool unique_only = false;
	std::vector<FromSource> from_sources;


	std::string to_sql() const override
	{
		std::string ret{ "SELECT " };

		if( unique_only )
			ret += "DISTINCT ";

		if( result_columns.empty() )
			ret += "*";
		else
			ret += std::accumulate( std::next(result_columns.begin()), result_columns.end(), result_columns[0].get_sql(),
				[]( std::string collector, const ResultColumn& column ){ return std::move(collector) + ", " + column.get_sql(); });

		ret += " FROM ";

		ret += std::accumulate( std::next( from_sources.begin()), from_sources.end(), from_sources[0].get_sql(),
				[]( std::string collector, const FromSource& source )
				{
					return std::move( collector ) /*+ join_op*/ + source.get_sql() /*+ join_constraint*/;
				});

		return ret;
	};
};

// class SimpleSelectStatement : public SQLiteStatement
// {
// public:
// 	SimpleSelectStatement( std::string table_name, std::string database_name = "", std::string table_alias = "" );

// 	SimpleSelectStatement& addColumn( Expression anExpression, std::string anAlias = "" );

// 	SimpleSelectStatement& addWhere( Expression filter );

// 	SimpleSelectStatement& addGroup( Expression group_expr );
// 	SimpleSelectStatement& addHaving( Expression filter );

// 	SimpleSelectStatement& addOrderingTerm( Expression anExpression, bool isAscending = true, std::string coll_name = "" );
// 	SimpleSelectStatement& addLimit( int limit, int offset = 0 );

// private:
// 	std::string	m_table_name;
// 	std::string	m_index_name;
// 	std::string	m_alias_name;

// 	std::vector<std::string> columns;

// 	Expression where_expr;
// 	std::vector<std::string> group_terms;
// 	Expression having_expr;

// 	std::vector<std::string> ordering_terms;
// 	std::pair<int,int> limits;

// 	virtual std::string to_sql() const;
// };

/**
 *  Builds an insert statement
 */
class InsertStatement : public SQLiteStatement
{
public:
	InsertStatement( std::string table_name, std::string schema_name = "" );

	InsertStatement& setAlias( std::string alias ) { m_alias = alias; return *this; };
	InsertStatement& addAssignment( const std::pair<std::string, Expression>& assignment ) { m_assignments.push_back( assignment ); return *this; }
	InsertStatement& setSelectStatement( SelectStatement stmt ) { m_select_stmt = stmt; return *this; }
	InsertStatement& setConflictResolution( eConflictResolution resolution ) { m_resolution = resolution; return *this; }

protected:
	std::string m_table_name;
	std::string m_schema_name;
	std::string m_alias;
	std::vector<std::pair<std::string, Expression>> m_assignments;
	std::optional<SelectStatement> m_select_stmt;
	eConflictResolution m_resolution;

	std::string to_sql() const override;
};

/**
 *  Builds an update statement
 */
class UpdateStatement : public SQLiteStatement
{
public:
	UpdateStatement( std::string table_name, std::string schema_name = "" );

	UpdateStatement& setAlias( std::string alias ) { m_alias = alias; return *this; };
	UpdateStatement& addAssignment( std::pair<std::string, Expression> assignment ) { m_assignments.push_back( assignment ); return *this; };
	UpdateStatement& setConflictResolution( eConflictResolution resolution ) { m_resolution = resolution; return *this; };
	UpdateStatement& setIndex( std::string index_name ) { m_index_name = index_name; return *this; };
	UpdateStatement& setCondition( Expression where ) { m_where = where; return *this; };

protected:
	std::string m_table_name;
	std::string m_schema_name;
	std::string m_alias;
	std::vector<std::pair<std::string, Expression>> m_assignments;
	std::string m_index_name;
	Expression m_where;
	eConflictResolution m_resolution;

	std::string to_sql() const override;
};

/**
 *  Builds a delete statement
 */
class DeleteStatement : public SQLiteStatement
{
public:
	DeleteStatement( std::string table_name, std::string schema_name = "" );

	DeleteStatement& setAlias( std::string alias ) { m_alias = alias; return *this; };
	DeleteStatement& setIndex( std::string index_name ) { m_index_name = index_name; return *this; };
	DeleteStatement& setCondition( Expression where ) { m_where = where; return *this; };

protected:
	std::string m_table_name;
	std::string m_schema_name;
	std::string m_alias;
	std::string m_index_name;
	Expression	m_where;

	std::string to_sql() const override;
};

/*
	DDF Section
 */
/**
 * https://sqlite.org/syntax/indexed-column.html
 */
class IndexedColumn
{
public:
	IndexedColumn( Expression expression );

	IndexedColumn& setCollation( std::string name ) { m_collation = name; return *this; }
	IndexedColumn& setDescending( bool on ) { m_descending = on; return *this; }

	std::string get_sql() const;

private:
	Expression m_expression;
	std::string m_collation;
	bool m_descending = false;
};

/**
 * https://sqlite.org/syntax/column-constraint.html
 */
class ColumnConstraint
{
public:
	enum class ConstraintTypes { PRIMARY, NOTNULL, UNIQUE, CHECK, DEFAULT, COLLATE, FOREIGN, GENERATED };

	static ColumnConstraint make_primary( std::string name = "");
	static ColumnConstraint make_notnull( std::string name = "");
	static ColumnConstraint make_unique( std::string name = "");
	static ColumnConstraint make_check( Expression expression, std::string name = "");
	static ColumnConstraint make_default( Expression expression, std::string name = "");
	static ColumnConstraint make_collate( std::string collate_name, std::string name = "");
	static ColumnConstraint make_foreign_key( std::string name = "");
	static ColumnConstraint make_generated( Expression expression, std::string name = "");

	ColumnConstraint& setDescending( bool on ) { is_descending = on; return *this; }
	ColumnConstraint& setAutoInc( bool on ) { is_autoinc = on; return *this; }
	ColumnConstraint& setStored( bool on ) { is_stored = on; return *this; }
	ColumnConstraint& setResolutionType( ConflictClause::ResolutionType type ) { conflict_clause = ConflictClause(type); return *this; }

	std::string get_sql() const;

private:
	std::string name;
	ConstraintTypes type;
	bool is_descending = false;
	bool is_autoinc = false;
	bool is_stored = false;
	ConflictClause conflict_clause = ConflictClause(ConflictClause::ResolutionType::RT_ABORT);
	Expression expression;
	std::string collate_name;

	ColumnConstraint( std::string name, ConstraintTypes type ) : name(name), type(type) {}
};

/**
 *  https://sqlite.org/syntax/column-def.html
 */
class ColumnDef
{
public:
	ColumnDef( std::string name, SQLiteTypes type = SQLiteTypes::StorageTypes::NONE );

	ColumnDef& add_constraint( const ColumnConstraint& constraint ) { m_constraints.emplace_back( std::move( constraint ) ); return *this; }

	std::string get_sql() const;

protected:
	std::string	m_name;
	SQLiteTypes m_type = SQLiteTypes::StorageTypes::NONE;
	std::vector<ColumnConstraint> m_constraints;
};

/**
 * https://sqlite.org/syntax/table-constraint.html
 */
class TableConstraint
{
public:
	enum class Type { PRIMARY, UNIQUE, CHECK, FOREIGN };

	// Factory constructors
	static TableConstraint make_primary( IndexedColumn column, ConflictClause::ResolutionType conflict_clause = ConflictClause::ResolutionType::RT_ABORT, std::string name = "" );
	static TableConstraint make_unique( IndexedColumn column, ConflictClause::ResolutionType conflict_clause = ConflictClause::ResolutionType::RT_ABORT, std::string name = "" );
	static TableConstraint make_check( Expression expression, std::string name = "" );
	static TableConstraint make_foreign_key( std::string column, std::string name = "" );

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
 * https://sqlite.org/lang_createtable.html
 * \todo add table options ( 'without rowid' and 'strict')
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
 * https://sqlite.org/lang_createindex.html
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

	std::string to_sql() const override;
};

/**
 * https://sqlite.org/lang_createview.html
 */
class CreateViewStatement : public SQLiteStatement
{
public:
	CreateViewStatement( std::string view_name, const SelectStatement& select, std::string schema_name = "");

	CreateViewStatement& setTempory(int tempory) { m_is_temp_db = tempory; return *this; };
	CreateViewStatement& setOverwrite(int overwrite) { m_is_overwrite = overwrite; return *this; };

protected:
	std::string m_view_name;
	std::string m_schema_name;
	bool m_is_temp_db = false;
	bool m_is_overwrite = true;
	SelectStatement m_select_stmt;

	std::string to_sql() const override;
};

/**
 * https://sqlite.org/lang_createtrigger.html
 */
class CreateTriggerStatement : public SQLiteStatement
{
private:
	enum class eWhenTypes { BEFORE, AFTER, INSTEAD_OF };

public:
	static CreateTriggerStatement DeleteTrigger( std::string trigger_name, std::string table_name, std::string schema_name = "");
	static CreateTriggerStatement InsertTrigger( std::string trigger_name, std::string table_name, std::string schema_name = "");
	static CreateTriggerStatement UpdateTrigger( std::string trigger_name, std::string table_name, std::string schema_name = "");

	CreateTriggerStatement& setTempory(int tempory) { m_is_temp_db = tempory; return *this; };
	CreateTriggerStatement& setOverwrite(int overwrite) { m_is_overwrite = overwrite; return *this; };

	CreateTriggerStatement& triggerBefore() { m_when = eWhenTypes::BEFORE; return *this; };
	CreateTriggerStatement& triggerAfter() { m_when = eWhenTypes::AFTER; return *this; };
	CreateTriggerStatement& triggerInstead() { m_when = eWhenTypes::INSTEAD_OF; return *this; };

	CreateTriggerStatement& addUpdateColumn(std::string column_name) { m_column_names.emplace_back( std::move( column_name ) ); return *this; };
	CreateTriggerStatement& addStatement( std::unique_ptr<SQLiteStatement> stmt) { m_statements.emplace_back( std::move(stmt) ); return *this; }
	CreateTriggerStatement& setCondition(Expression expression) { if( !expression.is_equal( EXPR_TRUE ) ) m_condition = expression; return *this; }

protected:
	enum class eTriggerSignals { TS_DELETE, TS_INSERT, TS_UPDATE };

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
		{ eTriggerSignals::TS_DELETE, " delete " },
		{ eTriggerSignals::TS_INSERT, " insert " },
		{ eTriggerSignals::TS_UPDATE, " update " }
	};

	CreateTriggerStatement( std::string trigger_name, eTriggerSignals signal, std::string table_name, std::string schema_name = "" );

	std::string to_sql() const override;
};

/**
 * https://sqlite.org/lang_droptable.html
 * https://sqlite.org/lang_dropindex.html
 * https://sqlite.org/lang_dropview.html
 * https://sqlite.org/lang_droptrigger.html
 *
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
	DropStatement( std::string name, bool only_existing = true, std::string schema_name = "")
		: SQLiteStatement(), m_name(name), m_schema(schema_name), m_only_existing( only_existing )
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

/// convenient typedefs

typedef DropStatement<DropTable>   DropTableStatement;
typedef DropStatement<DropIndex>   DropIndexStatement;
typedef DropStatement<DropView>    DropViewStatement;
typedef DropStatement<DropTrigger> DropTriggerStatement;

/**
 * \defgroup transaction_statements Transaction Statements
 * \brief SQLite transaction and savepoint statements.
 *
 * Provides strongly typed statement classes for starting, committing,
 * releasing, and rolling back SQLite transactions and savepoints.
 *
 * Each public statement type is implemented using the
 * TransactionStatement template and a corresponding policy type.
 *
 * SQLite reference:
 * - https://sqlite.org/lang_transaction.html
 * - https://sqlite.org/lang_savepoint.html
 *
 * @{
 */

/** \cond INTERNAL */

struct BeginTrans { std::string get_traits_sql() const { return std::string("BEGIN TRANSACTION;"); }; };
struct DeferredTrans { std::string get_traits_sql() const { return std::string("BEGIN DEFERRED TRANSACTION;"); }; };
struct ImmediateTrans { std::string get_traits_sql() const { return std::string("BEGIN IMMEDIATE TRANSACTION;"); }; };
struct ExclusiveTrans { std::string get_traits_sql() const { return std::string("BEGIN EXCLUSIVE TRANSACTION;"); }; };
struct CommitTrans { std::string get_traits_sql() const { return std::string("COMMIT TRANSACTION;"); }; };

struct SetSavepointTrans
{
	std::string get_traits_sql() const;

	void set_savepoint_name( std::string name ) { m_savepoint_name = name; };
	std::string m_savepoint_name;
};

struct UnsetSavepointTrans
{
	std::string get_traits_sql() const;

	void set_savepoint_name( std::string name ) { m_savepoint_name = name; };
	std::string m_savepoint_name;
};

struct RollbackTrans
{
	std::string get_traits_sql() const;

	void set_savepoint_name( std::string name ) { m_savepoint_name = name; };
	std::string m_savepoint_name;
};

/** \endcond */

/**
 * \brief Template implementing a transaction statement.
 *
 * \details
 * Combines the common SQLiteStatement interface with a policy type
 * that supplies the SQL text. Concrete public statement types are
 * provided through aliases below.
 *
 * \tparam TransactionTraits Policy that generates the statement SQL.
 *
 * The policy must provide a get_traits_sql() member function.
 */
template <typename TransactionTraits>
class TransactionStatement : public SQLiteStatement, public TransactionTraits
{
public:
	TransactionStatement() : SQLiteStatement(), TransactionTraits( ) { };

	/**
     * \brief Sets the savepoint name.
     * \param name Savepoint name.
     * \return Reference to this statement for method chaining.
     *
     * Intended for statement policies that support savepoint names.
     */
	TransactionStatement& set_savepoint_name( std::string name ) { TransactionTraits::set_savepoint_name( name ); return *this; }

protected:
	std::string to_sql() const override { return TransactionTraits::get_traits_sql(); }
};

typedef TransactionStatement<BeginTrans> 		BeginTransactionStatement;			/**< Creates a begin transacation statement: BEGIN TRANSACTION; */
typedef TransactionStatement<DeferredTrans> 	DeferredTransactionStatement;		/**< Creates a deferred transacation statement: BEGIN DEFERRED TRANSACTION; */
typedef TransactionStatement<ImmediateTrans> 	ImmediateTransactionStatement;		/**< Creates a immediate transacation statement: BEGIN IMMEDIATE TRANSACTION; */
typedef TransactionStatement<ExclusiveTrans> 	ExclusiveTransactionStatement;		/**< Creates a exclusive transacation statement: BEGIN EXCLUSIVE TRANSACTION; */
typedef TransactionStatement<CommitTrans> 		CommitTransactionStatement;			/**< Creates a commit transacation statement: COMMIT TRANSACTION; */
typedef TransactionStatement<SetSavepointTrans> SavepointTransactionStatement;		/**< Creates a savepoint statement: SAVEPOINT {name}; */
typedef TransactionStatement<UnsetSavepointTrans> ReleasepointTransactionStatement;	/**< Creates a release savepoint transacation statement: RELEASE SAVEPOINT {name}; */
typedef TransactionStatement<RollbackTrans> 	RollbackTransactionStatement;		/**< Creates a rollback transacation statement: ROLLBACK TRANSACTION; */

/** @} */