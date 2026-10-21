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
 *  @file sqlitemanipulation.cpp implementation of the CRUD classes
 *
 *
 *	Implements:
 *		InsertStatement	(Create)
 *		SelectStatement	(Read)
 *		UpdateStatement	(Update)
 *		DeleteStatement	(Delete)
 ******************************************************************/

#include "SQLiteBuilder.h"	 // own header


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

/* class InsertStatement */

std::vector<std::string> InsertStatement::ConflictStrings = { "", "OR ROLLBACK ", "OR REPLACE ", "OR FAIL ", "OR IGNORE " };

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
	m_column_values.push_back( std::string( value ) );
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

	ret = "INSERT " + ConflictStrings[m_resolution] + "INTO " + m_table_name;

	if( !m_column_names.empty() ) {
		ret += " ( " + fold_left<std::string>( m_column_names, ", " ) + " )"
			 + " VALUES"
			 + " ( " + fold_left<std::string>( m_column_values, ", " ) + " )";

	} else if( !m_select_core.empty() ) {
		ret += " " + m_select_core;
	} else
		ret += " DEFAULT VALUES";

	ret += ';';

	return ret;
}

/* class SelectStatement */

SingleSource::SingleSource( std::string table_name, std::string database_name )
{
	if( table_name.empty() )
        throw StatementError( "SingleSource invalid without a source name" );

	if( !database_name.empty() )
		m_table_name = database_name + ".";

	m_table_name += table_name;
}

SingleSource::SingleSource( SelectStatement& stmt )
{
	m_select_stmt = stmt.get_statement();
}

SingleSource& SingleSource::setAlias( std::string alias_name )
{
	m_alias_name = alias_name.empty() ? "" : std::string(" AS ") + alias_name;
	return *this;
}

SingleSource& SingleSource::indexBy( std::string index_name )
{
	m_index_name = index_name.empty() ? "" : std::string(" INDEXED BY ") + index_name;
	return *this;
}

std::string SingleSource::to_string() const
{
	return m_select_stmt.empty() ? m_table_name + m_alias_name + m_index_name : m_select_stmt + m_alias_name;
}

std::vector<std::string> SingleJoinSource::JoinOpStrings = { " INNER JOIN ", ", ", " LEFT JOIN ", " OUTER JOIN ", " LEFT OUTER JOIN " };

SingleJoinSource::SingleJoinSource( SingleSource& aSource, eJoinOperation operation )
	: join_op(operation), source(aSource)
{
}

SingleJoinSource& SingleJoinSource::AddConstraint( Expression anExpression )
{
	expr = ( anExpression.is_equal( EXPR_TRUE) ) ? "" : std::string( anExpression );
	return *this;
}

SingleJoinSource& SingleJoinSource::AddConstraint( std::vector<std::string> columnNames )
{
	column_names = columnNames;
	return *this;
}

std::string SingleJoinSource::to_string() const
{
	if( !expr.empty() )
		return JoinOpStrings[join_op] + source.to_string() +  " ON " + expr;
	else if( !column_names.empty() )
		return JoinOpStrings[join_op] + source.to_string() + " USING ( " + fold_left<std::string>( column_names, ", " ) + " )";
	else
		return JoinOpStrings[join_op] + source.to_string();
}

SelectCore::SelectCore(SingleSource aSingleSource ) : single_source( aSingleSource )
{
	if( single_source.empty() )
         throw StatementError( "selectcore invalid without a source name" );
}

SelectCore& SelectCore::addColumn( std::string aColumn, std::string aTable )
{
	columns.push_back( (aTable.empty() ? "" : aTable + ".") + aColumn );
	return *this;
}

SelectCore& SelectCore::addColumn( Expression anExpression, std::string anAlias )
{
	columns.push_back( std::string(anExpression) + ( anAlias.empty() ? "" : (std::string(" AS ") + anAlias) ) );
	return *this;
}


SelectCore& SelectCore::add( SingleJoinSource newJoinSource )
{
	joinsources.push_back( newJoinSource );
	return *this;
}

SelectCore& SelectCore::addOrderingTerm( Expression anExpression, bool isAscending, std::string coll_name )
{
	order_terms.push_back( std::string(anExpression) + ( coll_name.empty() ? "" : std::string(" COLLATE ") + coll_name ) + (!isAscending ? " DESC" : "" ) );
	return *this;
}

SelectCore& SelectCore::addWhere( Expression filter )
{
	where_expr = filter;
	return *this;
}

SelectCore& SelectCore::addHaving( Expression filter )
{
	having_expr = filter;
	return *this;
}

std::string SelectCore::to_string() const
{
	std::string column_string = columns.empty() ? "*" : fold_left<std::string>( columns, ", ");
	std::string joinsource_string = single_source + fold_left<SingleJoinSource>( joinsources, "" );
	std::string where_string = where_expr.is_equal( EXPR_TRUE ) ? "" : ( std::string( " WHERE " ) + std::string( where_expr ) );
	std::string group_string;

	if( ! order_terms.empty() ) {
		group_string = " GROUP BY ";
		group_string += fold_left<std::string>( order_terms, ", ");
		if( ! having_expr.is_equal(EXPR_TRUE) ) {
			group_string += " HAVING ";
			group_string += std::string( having_expr );
		}
	}

	return "SELECT " + column_string + " FROM " + joinsource_string +  where_string + group_string;
}

std::vector<std::string> SelectStatement::CombineOpStrings = {"UNION", "UNION ALL", "INTERSECT", "EXCEPT" };

SelectStatement::SelectStatement( SelectCore theCore ) : base_core(theCore)
{
}

SelectStatement& SelectStatement::add( SelectCore newCore, eCombineOperation operation )
{
	additional_cores.push_back( std::pair<SelectCore,eCombineOperation>(newCore, operation) );
	return *this;
}

SelectStatement& SelectStatement::addOrderingTerm( Expression anExpression, bool isAscending, std::string coll_name )
{
	order_terms.push_back( std::string(anExpression) + ( coll_name.empty() ? "" : std::string(" COLLATE ") + coll_name ) + (!isAscending ? " DESC" : "" ) );
	return *this;
}

SelectStatement& SelectStatement::add( int limit, int offset )
{
	limits = std::pair<int,int>( limit, offset );
	return *this;
}

std::string SelectStatement::to_string() const
{
	std::string result = std::string( base_core );

	if( ! additional_cores.empty() ) {
		for( auto it : additional_cores ) {
			result += " " + std::string( CombineOpStrings[(it).second] ) + " ";
			result += std::string( (it).first );
		}
	}

	if( ! order_terms.empty() ) {
		result += " ORDER BY ";
		result += fold_left<std::string>( order_terms, ", " );
	}

	if( limits.first ) {
		result += " LIMIT " + std::to_string(limits.first);
		if( limits.second )
			result += " OFFSET " + std::to_string(limits.second);
	}

	result += ';';

	return result;
}

SimpleSelectStatement::SimpleSelectStatement( std::string table_name, std::string database_name, std::string table_alias )
{
	if( table_name.empty() )
        throw StatementError( "SimpleSelectStatement invalid without a source name" );

	if( !database_name.empty() )
		m_table_name = database_name + ".";

	m_table_name += table_name;
	if( !table_alias.empty() )
		m_table_name += " AS " + table_alias;
}

SimpleSelectStatement& SimpleSelectStatement::addColumn( Expression anExpression, std::string anAlias )
{
	columns.push_back( std::string(anExpression) + ( anAlias.empty() ? "" : (std::string(" AS ") + anAlias) ) );
	return *this;
}

SimpleSelectStatement& SimpleSelectStatement::addWhere( Expression filter )
{
	where_expr = filter;
	return *this;
}

SimpleSelectStatement& SimpleSelectStatement::addGroup( Expression group_expr )
{
	group_terms.push_back( group_expr );
	return *this;
}

SimpleSelectStatement& SimpleSelectStatement::addHaving( Expression filter )
{
	having_expr = filter;
	return *this;
}


SimpleSelectStatement& SimpleSelectStatement::addOrderingTerm( Expression anExpression, bool isAscending, std::string coll_name )
{
	ordering_terms.push_back( std::string(anExpression) + ( coll_name.empty() ? "" : std::string(" COLLATE ") + coll_name ) + (!isAscending ? " DESC" : "" ) );
	return *this;
}

SimpleSelectStatement& SimpleSelectStatement::addLimit( int limit, int offset )
{
	limits = std::pair<int,int>( limit, offset );
	return *this;
}

std::string SimpleSelectStatement::to_string() const
{
	std::string result = std::string( "SELECT " );

	if( columns.empty() )
		result += "*";
	else
		result += fold_left<std::string>( columns, ", ");

	result += " FROM " + m_table_name;

	if( ! where_expr.is_equal( EXPR_TRUE ) )
		result += " WHERE " + std::string( where_expr );

	if( ! group_terms.empty() ) {
		result += " GROUP BY " + fold_left<std::string>( group_terms, ", ");

		if( ! having_expr.is_equal(EXPR_TRUE) )
			result += " HAVING " + std::string( having_expr );
	}

	if( ! ordering_terms.empty() )
		result += " ORDER BY " + fold_left<std::string>( ordering_terms, ", ");

	if( limits.first ) {
		result += " LIMIT " + std::to_string(limits.first);
		if( limits.second )
			result += " OFFSET " + std::to_string(limits.second);
	}

	result += ';';

	return result;
}


/* class UpdateStatement */

std::vector<std::string> UpdateStatement::ConflictStrings = { "", "OR ROLLBACK ", "OR REPLACE ", "OR FAIL ", "OR IGNORE " };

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
	m_assignments.push_back( column_name + " = " + std::string(value) );
	return *this;
}

UpdateStatement& UpdateStatement::indexBy( std::string index_name )
{
	m_index_name = index_name.empty() ? "" : ( " INDEXED BY " + index_name );
	return *this;
}

UpdateStatement& UpdateStatement::setCondition( Expression condition )
{
	m_condition = condition.is_equal( EXPR_TRUE ) ? "" : (" WHERE " + std::string( condition ));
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
		return "/* cannot create update statement */";		// throw an exception

	return "UPDATE " + ConflictStrings[m_resolution] + m_table_name + m_index_name + " SET " + fold_left<std::string>(m_assignments, ", " ) + m_condition + ';';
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
	m_condition = condition.is_equal( EXPR_TRUE ) ? "" : ( " WHERE " + std::string( condition ) );
	return *this;
}

std::string DeleteStatement::to_string() const
{
	return "DELETE FROM " + m_table_name + m_index_name + m_condition + ';';
}

