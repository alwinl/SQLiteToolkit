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

#include "SQLiteBuilder.h"	 // own header

#include <numeric>


/**
	join-op ::= , | [NATURAL ] [ INNER | CROSS | {[ LEFT] [OUTER]} ] JOIN

	join-constraint ::= [ ON expr | USING ( column-name [, column-name]* ) ]

	single-join-source ::= join-op single-source [join-constraint]
 */

/**
 * ordering-term ::= expr [COLLATE collation-name] [ASC|DESC]
 */
/**
	result-column ::= { expr [ [AS] column-alias] | [table-name .] *  }
*/

/**
	select-core ::= SELECT [DISTINCT | ALL] result-column [, result-column]*
							FROM single-source [ single-join-source ]*
							[WHERE expr]
							[GROUP BY ordering-term [, ordering-term]* [HAVING expr] ]
 */
/**

	select-statement ::= select-core [ { UNION [ALL] | INTERSECT | EXCEPT } select-core ]*
									[ORDER BY ordering-term [, ordering-term]*] [ LIMIT integer [ [, | OFFSET] integer ] ]
*/
/**
 *  Builds a delete sql statement
 *
 *	delete-statement ::= DELETE FROM [database-name .] table-name [ NOT INDEXED | INDEXED BY index-name ] [ WHERE expr ]
 */

/**
 *  Creates a sql update statement
 *
 *	update-assignment ::= column-name = expr
 *
 *	update-statement ::= UPDATE [ OR { ROLLBACK | ABORT | REPLACE | FAIL | IGNORE } ] [database-name .] table-name [ NOT INDEXED | INDEXED BY index-name ]
 *							SET	update-assignment [ , update-assignment ]*
 *							[WHERE expr]
 */

namespace {

	std::vector<std::string> ConflictStrings = { "", "OR ROLLBACK ", "OR REPLACE ", "OR FAIL ", "OR IGNORE " };

}

/* class InsertStatement */

InsertStatement::InsertStatement( std::string table_name, std::string database_name ) : SQLiteStatement(), m_resolution(ABORT)
{
	if( table_name.empty() )
        throw StatementError( "insert statement invalid without table name" );

	if( !database_name.empty() )
		m_table_name = database_name + ".";

	m_table_name += table_name;
}

InsertStatement& InsertStatement::addAssignment( std::string column_name, Expression value )
{
	m_column_names.push_back( column_name );
	m_column_values.push_back( value.to_sql() );
	return *this;
}

InsertStatement& InsertStatement::setConflictResolution( eConflictResolution resolution )
{
	m_resolution = resolution;
	return *this;
}

InsertStatement& InsertStatement::setSelectStatement( SelectCore stmt )
{
	m_select_core = stmt;
	return *this;
}

std::string InsertStatement::to_string() const
{
	std::string ret;

	auto fold = [](std::string collector, std::string item ) { return std::move(collector) + ", " + item; };

	ret = "INSERT " + ConflictStrings[m_resolution] + "INTO " + m_table_name;

	if( !m_column_names.empty() ) {
		ret += " ( " + std::accumulate( std::next( m_column_names.begin() ), m_column_names.end(), m_column_names[0], fold ) + " )"
			 + " VALUES"
			 + " ( " +  std::accumulate( std::next( m_column_values.begin() ), m_column_values.end(), m_column_values[0], fold ) + " )";

	} else if( !m_select_core.empty() ) {
		ret += " " + m_select_core;
	} else
		ret += " DEFAULT VALUES";

	ret += ';';

	return ret;
}

/* class UpdateStatement */

UpdateStatement::UpdateStatement( std::string table_name, std::string database_name ) : SQLiteStatement(), m_resolution(ABORT)
{
	if( table_name.empty() )
        throw StatementError( "update statement invalid without table name" );

	if( !database_name.empty() )
		m_table_name = database_name + ".";

	m_table_name += table_name;
}

UpdateStatement& UpdateStatement::addAssignment( std::string column_name, Expression value )
{
	m_assignments.push_back( column_name + " = " + value.to_sql() );
	return *this;
}

UpdateStatement& UpdateStatement::indexBy( std::string index_name )
{
	m_index_name = index_name.empty() ? "" : ( " INDEXED BY " + index_name );
	return *this;
}

UpdateStatement& UpdateStatement::setCondition( Expression condition )
{
	m_condition = condition.is_equal( EXPR_TRUE ) ? "" : (" WHERE " + condition.to_sql() );
	return *this;
}

UpdateStatement& UpdateStatement::setConflictResolution( eConflictResolution resolution )
{
	m_resolution = resolution;
	return *this;
}

std::string UpdateStatement::to_string() const
{
	if( m_assignments.empty() )
		throw StatementError( "update statement invalid assignements" );

	auto fold = [](std::string collector, std::string item ) { return std::move(collector) + ", " + item; };

	return "UPDATE " + ConflictStrings[m_resolution] + m_table_name + m_index_name + " SET "
				+ std::accumulate( std::next( m_assignments.begin() ), m_assignments.end(), m_assignments[0], fold )
				+ m_condition + ';';
}

/* class DeleteStatement */

DeleteStatement::DeleteStatement( std::string table_name, std::string database_name ) : SQLiteStatement()
{
	if( table_name.empty() )
        throw StatementError( "delete statement invalid without table name" );

    if( !database_name.empty() )
        m_table_name = database_name + ".";

    m_table_name += table_name;
}

DeleteStatement& DeleteStatement::indexBy( std::string index_name )
{
	m_index_name = index_name.empty() ? "" : ( " INDEXED BY " + index_name );
	return *this;
}

DeleteStatement& DeleteStatement::setCondition( Expression condition )
{
	m_condition = condition.is_equal( EXPR_TRUE ) ? "" : ( " WHERE " + condition.to_sql() );
	return *this;
}

std::string DeleteStatement::to_string() const
{
	return "DELETE FROM " + m_table_name + m_index_name + m_condition + ';';
}

