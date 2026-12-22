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

/**
 *  @file sqliteaction.cc implementation of the CRUD classes except select
 *
 *
 *	Implements:
 *		InsertStatement	(Create)
 *		UpdateStatement	(Update)
 *		DeleteStatement	(Delete)
 ******************************************************************/

#include "sqlitebuilder.h"	 // own header

#include <numeric>

/**
 *  Creates a sql update statement
 *
 *	update-statement ::= UPDATE [ OR { ROLLBACK | ABORT | REPLACE | FAIL | IGNORE } ] [database-name .] table-name [ NOT INDEXED | INDEXED BY index-name ]
 *							SET	update-assignment [ , update-assignment ]*
 *							[WHERE expr]
 *
 *	update-assignment ::= column-name = expr
 */

namespace {

	std::vector<std::string> ConflictStrings = { "", "OR ROLLBACK ", "OR REPLACE ", "OR FAIL ", "OR IGNORE " };

}

/* class InsertStatement */

InsertStatement::InsertStatement( std::string table_name, std::string schema_name )
	: SQLiteStatement(), m_table_name( table_name ), m_schema_name(schema_name), m_select_stmt( std::nullopt ), m_resolution(eConflictResolution::CR_ABORT)
{
	if( m_table_name.empty() )
        throw StatementError( "insert statement invalid without table name" );

	if( m_table_name.substr(0, 7) == "sqlite_" )
        throw StatementError( "table name is not allowed to start with \"sqlite_\"" );

	// We are not suppporting attached databases yet, so schema_name is only allowed to be "temp"
	// or "main". No schema name means main database.
	if( !schema_name.empty() && schema_name != "main" && schema_name != "temp" )
		throw StatementError( "Attached databases are currently not supported" );
}

std::string InsertStatement::to_sql() const
{
	std::string ret;

	// auto fold = [](std::string collector, std::string item ) { return std::move(collector) + ", " + item; };

	ret = "INSERT ";

	if( m_resolution != eConflictResolution::CR_ABORT )
		ret += "OR " + ::to_sql(m_resolution) + " ";

	ret += "INTO ";

	if( !m_schema_name.empty() )
		ret += m_schema_name + ".";

	ret += m_table_name;

	if( !m_alias.empty() )
		ret += " AS " + m_alias;

	if( !m_assignments.empty() ) {
		ret += " ( ";
		ret	+= std::accumulate( std::next( m_assignments.begin() ), m_assignments.end(), m_assignments[0].first,
				[]( std::string collector, const std::pair<std::string, Expression>& assignment ){
					 return std::move(collector) + ", " + assignment.first;
				});
		ret	+= " ) VALUES ( ";
		ret	+= std::accumulate( std::next( m_assignments.begin() ), m_assignments.end(), m_assignments[0].second.to_sql(),
				[]( std::string collector, const std::pair<std::string, Expression>& assignment ){
					 return std::move(collector) + ", " + assignment.second.to_sql();
				});
		ret	+= " )";

	} else if( m_select_stmt.has_value() ) {
		ret += " " + m_select_stmt->get_sql();
		ret.pop_back();		// remove the terminator
	} else
		ret += " DEFAULT VALUES";

	return ret + ';';
}

/* class UpdateStatement */

UpdateStatement::UpdateStatement( std::string table_name, std::string schema_name )
	: SQLiteStatement(), m_table_name( table_name ), m_schema_name(schema_name), m_resolution(eConflictResolution::CR_ABORT)
{
	if( m_table_name.empty() )
        throw StatementError( "update statement invalid without table name" );

	if( m_table_name.substr(0, 7) == "sqlite_" )
        throw StatementError( "table name is not allowed to start with \"sqlite_\"" );

	// We are not suppporting attached databases yet, so schema_name is only allowed to be "temp"
	// or "main". No schema name means main database.
	if( !schema_name.empty() && schema_name != "main" && schema_name != "temp" )
		throw StatementError( "Attached databases are currently not supported" );
}

std::string UpdateStatement::to_sql() const
{
	if( m_assignments.empty() )
		throw StatementError( "update statement invalid assignements" );

	std::string ret = "UPDATE ";

	if( m_resolution != eConflictResolution::CR_ABORT )
		ret += "OR " + ::to_sql(m_resolution) + " ";

	if( !m_schema_name.empty() )
		ret += m_schema_name + ".";

	ret += m_table_name;

	if( !m_alias.empty() )
		ret += " AS " + m_alias;

	if( !m_index_name.empty() )
		ret += " INDEXED BY " + m_index_name;

	ret += " SET ";

	ret += std::accumulate( std::next( m_assignments.begin() ), m_assignments.end(), m_assignments[0].first + " = " + m_assignments[0].second.to_sql(),
			[]( std::string collector, std::pair<std::string, Expression> assignment ) {
				 return std::move(collector) + ", " + assignment.first + " = " + assignment.second.to_sql();
			} );

	if( !m_where.is_equal( EXPR_TRUE ) )
		ret += " WHERE " + m_where.to_sql();

	return ret + ';';
}

/* class DeleteStatement */

DeleteStatement::DeleteStatement( std::string table_name, std::string schema_name )
	: SQLiteStatement(), m_table_name( table_name ), m_schema_name(schema_name), m_where( EXPR_TRUE )
{
	if( m_table_name.empty() )
        throw StatementError( "delete statement invalid without table name" );

	if( m_table_name.substr(0, 7) == "sqlite_" )
        throw StatementError( "table name is not allowed to start with \"sqlite_\"" );

	// We are not suppporting attached databases yet, so schema_name is only allowed to be "temp"
	// or "main". No schema name means main database.
	if( !schema_name.empty() && schema_name != "main" && schema_name != "temp" )
		throw StatementError( "Attached databases are currently not supported" );
}

std::string DeleteStatement::to_sql() const
{
	std::string ret( "DELETE FROM " );

	if( !m_schema_name.empty() )
		ret += m_schema_name + ".";

	ret += m_table_name;

	if( !m_alias.empty() )
		ret += " AS " + m_alias;

	if( !m_index_name.empty() )
		ret += " INDEXED BY " + m_index_name;

	if( !m_where.is_equal( EXPR_TRUE ) )
		ret += " WHERE " + m_where.to_sql();

	return ret + ';';
}

