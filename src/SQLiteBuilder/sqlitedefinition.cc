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
 */

/**
 *  @file sqlitedefinition.cc implementation of the DDF classes
 *
 *
 *	Implements:
 *		ForeignKeyClause
 *		ColumnDef
 *
 *		CreateTableStatement
 *		CreateIndexStatement
 *		CreateViewStatement
 *		CreateTriggerStatement
 *
 *		DropStatement
 * https://sqlite.org/lang.html
 ******************************************************************/

#include "sqlitebuilder.h"	 // own header

#include <numeric>

/**
 * https://sqlite.org/syntax/indexed-column.html
 */
IndexedColumn::IndexedColumn( Expression expression ) : m_expression( expression )
{
	if( expression.to_sql().empty() )
			throw StatementError( "Cannot create a named indexed column without a name" );
}

std::string IndexedColumn::get_sql() const
{
	std::string ret = m_expression.to_sql();

	if( ! m_collation.empty() ) ret += " collate " + m_collation;
	if( m_descending ) ret += " desc";

	return ret;
}

/**
 * https://sqlite.org/syntax/column-constraint.html
 */
ColumnConstraint ColumnConstraint::make_primary( std::string name )
{
	ColumnConstraint constraint( name, ConstraintTypes::PRIMARY );
	return constraint;
}

ColumnConstraint ColumnConstraint::make_notnull( std::string name )
{
	ColumnConstraint constraint( name, ConstraintTypes::NOTNULL );
	return constraint;
}

ColumnConstraint ColumnConstraint::make_unique( std::string name )
{
	ColumnConstraint constraint( name, ConstraintTypes::UNIQUE );
	return constraint;
}

ColumnConstraint ColumnConstraint::make_check( Expression expression, std::string name )
{
	ColumnConstraint constraint( name, ConstraintTypes::CHECK );
	constraint.expression = expression;
	return constraint;
}

ColumnConstraint ColumnConstraint::make_default( Expression expression, std::string name )
{
	ColumnConstraint constraint( name, ConstraintTypes::DEFAULT );
	constraint.expression = expression;
	return constraint;
}

ColumnConstraint ColumnConstraint::make_collate( std::string collate_name, std::string name )
{
	ColumnConstraint constraint( name, ConstraintTypes::COLLATE );
	constraint.collate_name = collate_name;
	return constraint;
}

ColumnConstraint ColumnConstraint::make_foreign_key( std::string name )
{
	ColumnConstraint constraint( name, ConstraintTypes::FOREIGN );
	return constraint;
}

ColumnConstraint ColumnConstraint::make_generated( Expression expression, std::string name )
{
	ColumnConstraint constraint( name, ConstraintTypes::GENERATED );
	constraint.expression = expression;
	return constraint;
}

std::string ColumnConstraint::get_sql() const
{
	std::string ret;

	if( ! name.empty() )
		ret += "CONSTRAINT " + name;

	switch( type ) {
	case ConstraintTypes::PRIMARY:
		ret += "PRIMARY KEY";
		if( is_descending ) ret += " DESC";
		if( conflict_clause != eConflictResolution::CR_ABORT )
			ret += " ON CONFLICT " + to_sql(conflict_clause);
		if( is_autoinc ) ret += " AUTOINCREMENT";
		break;

	case ConstraintTypes::NOTNULL:
		ret += " NOT NULL";
		if( conflict_clause != eConflictResolution::CR_ABORT )
			ret += " ON CONFLICT " + to_sql(conflict_clause);
		break;

	case ConstraintTypes::UNIQUE:
		ret += " UNIQUE";
		if( conflict_clause != eConflictResolution::CR_ABORT )
			ret += " ON CONFLICT " + to_sql(conflict_clause);
		break;

	case ConstraintTypes::CHECK:
		ret += " CHECK( " + expression.to_sql() + " )";
		break;

	case ConstraintTypes::DEFAULT:
		ret += " DEFAULT( " + expression.to_sql() + " )";
		break;

	case ConstraintTypes::COLLATE:
		ret += " COLLATE " + collate_name;
		break;

	case ConstraintTypes::FOREIGN:
		// ret += " FOREIGN KEY ";
		break;

	case ConstraintTypes::GENERATED:
		ret += " AS ( " +  expression.to_sql() + " )";
		if( is_stored )
			ret += "STORED";
		break;
	};

	return ret;
}

/**
 * https://sqlite.org/syntax/column-def.html
 */
ColumnDef ColumnDef::make_integer( std::string name ) { return ColumnDef( name, eStorageTypes::INTEGER ); }
ColumnDef ColumnDef::make_text( std::string name ) { return ColumnDef( name, eStorageTypes::TEXT ); }
ColumnDef ColumnDef::make_blob( std::string name ) { return ColumnDef( name, eStorageTypes::BLOB ); }
ColumnDef ColumnDef::make_real( std::string name ) { return ColumnDef( name, eStorageTypes::REAL ); }
ColumnDef ColumnDef::make_numeric( std::string name ) { return ColumnDef( name, eStorageTypes::NUMERIC ); }

ColumnDef::ColumnDef( std::string name, eStorageTypes type ) : m_name( name ), m_type(type) { }

std::string ColumnDef::get_sql() const
{
	if( m_name.empty() )
		throw StatementError( "error invalid column" );

	std::string sql = "\"" + m_name + "\" " + to_sql( m_type );

	if( ! m_constraints.empty() )
		sql += std::accumulate( std::next( m_constraints.begin() ), m_constraints.end(), m_constraints[0].get_sql(),
				[]( std::string init, const ColumnConstraint& constraint )
					{ return std::move( init ) + constraint.get_sql(); }
		);

	return sql;
}

/**
 * https://sqlite.org/syntax/table-constraint.html
 */
// Factory constructors
TableConstraint TableConstraint::make_primary( IndexedColumn column, eConflictResolution conflict_clause, std::string name )
{
	TableConstraint constraint( name, Type::PRIMARY, conflict_clause );
	constraint.m_indexed_columns.push_back( column );
	return constraint;
}

TableConstraint TableConstraint::make_unique( IndexedColumn column, eConflictResolution conflict_clause, std::string name )
{
	TableConstraint constraint( name, Type::UNIQUE, conflict_clause );
	constraint.m_indexed_columns.push_back( column );
	return constraint;
}

TableConstraint TableConstraint::make_check( Expression expression, std::string name )
{
	TableConstraint constraint( name, Type::CHECK );
	constraint.expression = expression;
	return constraint;
}

TableConstraint TableConstraint::make_foreign_key( std::string column, std::string name )
{
	TableConstraint constraint( name, Type::FOREIGN );
	constraint.column_names.push_back( column );
	return constraint;
}

std::string TableConstraint::get_sql() const
{
	std::string ret;

	if( !name.empty() )
		ret = "CONTSTRAINT " + name;

	if( type == Type::PRIMARY ) {

		ret += "PRIMARY KEY( ";

		if( is_auto_increment ) {
			ret += m_indexed_columns[0].get_sql() + " AUTOINCREMENT";
		} else {
			ret += std::accumulate( std::next( m_indexed_columns.begin() ), m_indexed_columns.end(), m_indexed_columns[0].get_sql(),
							[](std::string collector, const IndexedColumn& item ){ return std::move(collector) + ", " + item.get_sql(); }
					);
		}

		ret += " )";

		if( conflict_clause != eConflictResolution::CR_ABORT )
			ret += " ON CONFLICT " + ::to_sql(conflict_clause);

	} else if( type == Type::UNIQUE ) {

		ret += "UNIQUE( "
			+ 	 std::accumulate( std::next( m_indexed_columns.begin() ), m_indexed_columns.end(), m_indexed_columns[0].get_sql(),
						[](std::string collector, const IndexedColumn& item ){ return std::move(collector) + ", " + item.get_sql(); }
				)
			+ " )";

		if( conflict_clause != eConflictResolution::CR_ABORT )
			ret += " ON CONFLICT " + ::to_sql(conflict_clause);

	} else if( type == Type::CHECK ) {

		ret += "CHECK( "
			+ expression.to_sql()
			+ " )";

	} else if( type == Type::FOREIGN) {

		ret += "FOREIGN KEY( "
			+ 	 std::accumulate( std::next( column_names.begin() ), column_names.end(), column_names[0],
						[](std::string collector, const std::string& item ){ return std::move(collector) + ", " + item; }
					)
			+ " )";
	}

	return ret;
}

/**
 * https://sqlite.org/lang_createtable.html
 */
CreateTableStatement::CreateTableStatement( std::string table_name, std::string schema_name )
	: SQLiteStatement( ), m_table_name(table_name), m_schema_name(schema_name)
{
	if( m_table_name.empty() )
        throw StatementError( "create table statement invalid without table name" );

	if( m_table_name.substr(0, 7) == "sqlite_" )
        throw StatementError( "table name is not allowed to start with \"sqlite_\"" );

	// We are not suppporting attached databases yet, so schema_name is only allowed to be "temp"
	// or "main". No schema name means main database.
	if( !schema_name.empty() && schema_name != "main" && schema_name != "temp" )
		throw StatementError( "Attached databases are currently not supported" );
}

std::string CreateTableStatement::to_sql() const
{
	if( m_columns.empty() && !m_select_stmt.has_value() )
        throw StatementError( "create table statement invalid without columns or a select statement" );

	std::string ret( "CREATE TABLE " );

	if( ! m_is_overwrite )
		ret += "IF NOT EXISTS ";

	ret += "\"";
	if( m_is_temp_db )
		ret += "temp.";
	else if( !m_schema_name.empty() )
		ret += m_schema_name + ".";

	ret += m_table_name;
	ret += "\"";

	if( m_select_stmt.has_value() )
		ret += " AS " + m_select_stmt->get_sql();	// the get_sql call already adds a ';'
	else {
		ret += "( ";

		ret += std::accumulate( std::next( m_columns.begin() ), m_columns.end(), m_columns[0].get_sql(),
			[](std::string collector, const ColumnDef& item )
				{ return std::move(collector) + ", " + item.get_sql(); }
		);

		if( ! m_constraints.empty() )
			ret += std::accumulate( m_constraints.begin(), m_constraints.end(), std::string(),
				[]( std::string collector, const TableConstraint& constraint )
					{ return std::move( collector) + ", " + constraint.get_sql(); }
		 );


		ret += " );";
	}

	return ret;
}

/**
 * https://sqlite.org/lang_createindex.html
 */
CreateIndexStatement::CreateIndexStatement(std::string index_name, std::string table_name, std::string schema_name)
	: SQLiteStatement( ), m_index_name(index_name), m_schema_name(schema_name), m_table_name(table_name)
{
	if( m_index_name.empty() || m_table_name.empty() )
        throw StatementError( "create index statement invalid without an index and a table name" );

	if( m_index_name.substr(0, 7) == "sqlite_" )
        throw StatementError( "index name is not allowed to start with \"sqlite_\"" );

	// We are not suppporting attached databases yet, so schema_name is only allowed to be "temp"
	// or "main". No schema name means main database.
	if( !schema_name.empty() && schema_name != "main" && schema_name != "temp" )
		throw StatementError( "Attached databases are currently not supported" );
}

std::string CreateIndexStatement::to_sql() const
{
	if( m_indexed_columns.empty() )
        throw StatementError( "create index statement invalid without a column" );

	std::string ret( "CREATE " );

	if( m_unique )
		ret += "UNIQUE ";

	ret += "index";

	if( ! m_is_overwrite )
		ret += "IF NOT EXISTS ";

	if( m_is_temp_db )
		ret += "temp.";
	else if( !m_schema_name.empty() )
		ret += m_schema_name + ".";

	ret += m_index_name + " ON " + m_table_name + "( ";

	auto column_collector = [](std::string collector, const IndexedColumn& item ) { return std::move(collector) + ", " + item.get_sql(); };

	ret += std::accumulate( std::next( m_indexed_columns.begin() ), m_indexed_columns.end(), m_indexed_columns[0].get_sql(), column_collector );

	ret += " );";

	if( ! m_where.is_equal( EXPR_TRUE ) )
		ret += m_where.to_sql();

	return ret + ';';
}

/**
 * https://sqlite.org/lang_createview.html
 */
CreateViewStatement::CreateViewStatement( std::string view_name, const SelectStatement& select, std::string schema_name )
	: SQLiteStatement( ), m_view_name(view_name), m_schema_name(schema_name), m_select_stmt(select)
{
	if( m_view_name.empty() )
        throw StatementError( "create view statement invalid without a name" );

	if( m_view_name.substr(0, 7) == "sqlite_" )
        throw StatementError( "view name is not allowed to start with \"sqlite_\"" );

	// We are not suppporting attached databases yet, so schema_name is only allowed to be "temp"
	// or "main". No schema name means main database.
	if( !schema_name.empty() && schema_name != "main" && schema_name != "temp" )
		throw StatementError( "Attached databases are currently not supported" );
}

std::string CreateViewStatement::to_sql() const
{
	std::string ret( "CREATE VIEW " );

	if( ! m_is_overwrite )
		ret += "IF NOT EXISTS ";

	if( m_is_temp_db )
		ret += "temp.";
	else if( !m_schema_name.empty() )
		ret += m_schema_name + ".";

	return 	ret + m_view_name + " AS " + m_select_stmt.get_sql() + ';';
}

/**
 * https://sqlite.org/lang_createtrigger.html
 */
CreateTriggerStatement::CreateTriggerStatement( std::string trigger_name, eTriggerSignals signal, std::string table_name, std::string schema_name )
	: SQLiteStatement( ), m_trigger_name(trigger_name), m_schema_name(schema_name), m_signal( signal), m_table_name( table_name )
{
	if( m_trigger_name.empty() || m_table_name.empty() )
        throw StatementError( "create trigger statement invalid without a trigger or table name" );

	if( m_trigger_name.substr(0, 7) == "sqlite_" )
        throw StatementError( "trigger name is not allowed to start with \"sqlite_\"" );

	// We are not suppporting attached databases yet, so schema_name is only allowed to be "temp"
	// or "main". No schema name means main database.
	if( !schema_name.empty() && schema_name != "main" && schema_name != "temp" )
		throw StatementError( "Attached databases are currently not supported" );
}

CreateTriggerStatement CreateTriggerStatement::make_delete( std::string trigger_name, std::string table_name, std::string schema_name )
{
	return CreateTriggerStatement( trigger_name, eTriggerSignals::TS_DELETE, table_name, schema_name );
}

CreateTriggerStatement CreateTriggerStatement::make_insert( std::string trigger_name, std::string table_name, std::string schema_name )
{
	return CreateTriggerStatement( trigger_name, eTriggerSignals::TS_INSERT, table_name, schema_name );
}

CreateTriggerStatement CreateTriggerStatement::make_update( std::string trigger_name, std::string table_name, std::string schema_name )
{
	return CreateTriggerStatement( trigger_name, eTriggerSignals::TS_UPDATE, table_name, schema_name );
}


std::string CreateTriggerStatement::to_sql() const
{
	if( m_statements.empty() )
		throw StatementError( "Need statements to run on a trigger" );

	std::string ret( "CREATE TRIGGER " );

	if( ! m_is_overwrite )
		ret += "IF NOT EXISTS ";

	if( m_is_temp_db )
		ret += "temp.";
	else if( !m_schema_name.empty() )
		ret += m_schema_name + ".";

	ret += m_trigger_name;

	ret += whentype_strings.at(m_when) + signal_strings.at(m_signal);

	if( m_signal == eTriggerSignals::TS_UPDATE && !m_column_names.empty() ) {
		ret += " ON "
			+ std::accumulate( std::next( m_column_names.begin()), m_column_names.end(), m_column_names[0],
				[](std::string collector, const std::string& item) { return std::move( collector) + ", " + item; }
				);
	}

	ret += m_table_name;

	if( !m_condition.is_equal( EXPR_TRUE) )
		ret += m_condition.to_sql();

	ret += " BEGIN "
		+  std::accumulate( std::next( m_statements.begin()), m_statements.end(), m_statements[0].get()->get_sql(),
				[](std::string collector, const std::unique_ptr<SQLiteStatement>& item) { return std::move( collector) + item.get()->get_sql(); }
			);
		+ " END ";

	return ret;
}

/**
 * https://sqlite.org/lang_savepoint.html
 */
std::string SetSavepointTrans::get_traits_sql() const
{
	if( m_savepoint_name.empty() )
		throw StatementError( "No Savepoint name defined");

	return std::string( "SAVEPOINT " ) + m_savepoint_name + ';';
}

std::string UnsetSavepointTrans::get_traits_sql() const
{
	if( m_savepoint_name.empty() )
		throw StatementError( "No Savepoint name defined");

	return std::string( "RELEASE " ) + m_savepoint_name + ';';
}

std::string RollbackTrans::get_traits_sql() const
{
	std::string statement("ROLLBACK TRANSACTION");
	if( !m_savepoint_name.empty() )
		statement +=  std::string(" TO ") + m_savepoint_name;

	statement += ';';

	return statement;
}
