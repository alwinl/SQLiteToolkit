/*
 * Copyright 2026 Alwin Leerling <dna.leerling@gmail.com>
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

#include "sqlitebuilder.h"

#include <numeric>

/* class SelectStatement */

// SingleSource::SingleSource( std::string table_name, std::string schema_name )
// 	: m_table_name(table_name), m_schema_name(schema_name)
// {
// 	if( m_table_name.empty() )
//         throw StatementError( "create table statement invalid without table name" );

// 	if( m_table_name.substr(0, 7) == "sqlite_" )
//         throw StatementError( "table name is not allowed to start with \"sqlite_\"" );

// 	// We are not suppporting attached databases yet, so schema_name is only allowed to be "temp"
// 	// or "main". No schema name means main database.
// 	if( !schema_name.empty() && schema_name != "main" && schema_name != "temp" )
// 		throw StatementError( "Attached databases are currently not supported" );
// }

// SingleSource::SingleSource( SelectStatement& stmt )
// {
// 	m_select_stmt = stmt.get_sql();
// }

// SingleSource& SingleSource::indexBy( std::string index_name )
// {
// 	m_index_name = index_name.empty() ? "" : std::string(" INDEXED BY ") + index_name;
// 	return *this;
// }

// std::string SingleSource::to_sql() const
// {
// 	return m_select_stmt.empty() ? m_table_name + m_alias_name + m_index_name : m_select_stmt + m_alias_name;
// }








// std::vector<std::string> SingleJoinSource::JoinOpStrings = { " INNER JOIN ", ", ", " LEFT JOIN ", " OUTER JOIN ", " LEFT OUTER JOIN " };

// SingleJoinSource::SingleJoinSource( SingleSource& aSource, eJoinOperation operation )
// 	: join_op(operation), source(aSource)
// {
// }

// SingleJoinSource& SingleJoinSource::AddConstraint( Expression anExpression )
// {
// 	expr = ( anExpression.is_equal( EXPR_TRUE) ) ? "" : anExpression.to_sql();
// 	return *this;
// }

// SingleJoinSource& SingleJoinSource::AddConstraint( std::vector<std::string> columnNames )
// {
// 	column_names = columnNames;
// 	return *this;
// }

// std::string SingleJoinSource::to_sql() const
// {
// 	auto fold = [](std::string collector, std::string item ) { return std::move(collector) + ", " + item; };

// 	if( !expr.empty() )
// 		return JoinOpStrings[join_op] + source.to_sql() +  " ON " + expr;
// 	else if( !column_names.empty() )
// 		return JoinOpStrings[join_op] + source.to_sql() + " USING ( "
// 				+ std::accumulate( std::next( column_names.begin() ), column_names.end(), column_names[0], fold ) + " )";
// 	else
// 		return JoinOpStrings[join_op] + source.to_sql();
// }

// SelectCore::SelectCore(SingleSource aSingleSource ) : single_source( aSingleSource )
// {
// 	if( single_source.empty() )
//          throw StatementError( "selectcore invalid without a source name" );
// }

// SelectCore& SelectCore::addColumn( std::string aColumn, std::string aTable )
// {
// 	columns.push_back( (aTable.empty() ? "" : aTable + ".") + aColumn );
// 	return *this;
// }

// SelectCore& SelectCore::addColumn( Expression anExpression, std::string anAlias )
// {
// 	columns.push_back( anExpression.to_sql() + ( anAlias.empty() ? "" : (std::string(" AS ") + anAlias) ) );
// 	return *this;
// }


// SelectCore& SelectCore::add( SingleJoinSource newJoinSource )
// {
// 	joinsources.push_back( newJoinSource );
// 	return *this;
// }

// SelectCore& SelectCore::addOrderingTerm( Expression anExpression, bool isAscending, std::string coll_name )
// {
// 	order_terms.push_back( anExpression.to_sql() + ( coll_name.empty() ? "" : std::string(" COLLATE ") + coll_name ) + (!isAscending ? " DESC" : "" ) );
// 	return *this;
// }

// SelectCore& SelectCore::addWhere( Expression filter )
// {
// 	where_expr = filter;
// 	return *this;
// }

// SelectCore& SelectCore::addHaving( Expression filter )
// {
// 	having_expr = filter;
// 	return *this;
// }

// std::string SelectCore::to_sql() const
// {
// 	auto fold = [](std::string collector, std::string item ) { return std::move(collector) + ", " + item; };

// 	auto fold_singlesource = [](std::string collector, const SingleJoinSource& source) { return std::move( collector ) + source.get_sql(); };

// 	std::string column_string = columns.empty() ? "*" : std::accumulate( std::next( columns.begin() ), columns.end(), columns[0], fold );

// 	std::string joinsource_string = single_source + std::accumulate( joinsources.begin(), joinsources.end(), std::string(), fold_singlesource );

// 	std::string where_string = where_expr.is_equal( EXPR_TRUE ) ? "" : ( std::string( " WHERE " ) + where_expr.to_sql() );
// 	std::string group_string;

// 	if( ! order_terms.empty() ) {
// 		group_string = " GROUP BY " + std::accumulate( std::next( order_terms.begin() ), order_terms.end(), order_terms[0], fold );

// 		if( ! having_expr.is_equal(EXPR_TRUE) ) {
// 			group_string += " HAVING ";
// 			group_string += having_expr.to_sql();
// 		}
// 	}

// 	return "SELECT " + column_string + " FROM " + joinsource_string +  where_string + group_string;
// }

// std::vector<std::string> SelectStatement::CombineOpStrings = {"UNION", "UNION ALL", "INTERSECT", "EXCEPT" };

// SelectStatement::SelectStatement( SelectCore theCore ) : base_core(theCore)
// {
// }

// SelectStatement& SelectStatement::add( SelectCore newCore, eCombineOperation operation )
// {
// 	additional_cores.push_back( std::pair<SelectCore,eCombineOperation>(newCore, operation) );
// 	return *this;
// }

// SelectStatement& SelectStatement::addOrderingTerm( Expression anExpression, bool isAscending, std::string coll_name )
// {
// 	order_terms.push_back( anExpression.to_sql() + ( coll_name.empty() ? "" : std::string(" COLLATE ") + coll_name ) + (!isAscending ? " DESC" : "" ) );
// 	return *this;
// }

// SelectStatement& SelectStatement::add( int limit, int offset )
// {
// 	limits = std::pair<int,int>( limit, offset );
// 	return *this;
// }

// std::string SelectStatement::to_sql() const
// {
// 	std::string result = std::string( base_core );

// 	if( ! additional_cores.empty() ) {
// 		for( auto it : additional_cores ) {
// 			result += " " + std::string( CombineOpStrings[(it).second] ) + " ";
// 			result += std::string( (it).first );
// 		}
// 	}

// 	if( ! order_terms.empty() ) {
// 		auto fold = [](std::string collector, std::string item ) { return std::move(collector) + ", " + item; };

// 		result += " ORDER BY " + std::accumulate( std::next( order_terms.begin() ), order_terms.end(), order_terms[0], fold );
// 	}

// 	if( limits.first ) {
// 		result += " LIMIT " + std::to_string(limits.first);
// 		if( limits.second )
// 			result += " OFFSET " + std::to_string(limits.second);
// 	}

// 	result += ';';

// 	return result;
// }

// SimpleSelectStatement::SimpleSelectStatement( std::string table_name, std::string database_name, std::string table_alias )
// {
// 	if( table_name.empty() )
//         throw StatementError( "SimpleSelectStatement invalid without a source name" );

// 	if( !database_name.empty() )
// 		m_table_name = database_name + ".";

// 	m_table_name += table_name;
// 	if( !table_alias.empty() )
// 		m_table_name += " AS " + table_alias;
// }

// SimpleSelectStatement& SimpleSelectStatement::addColumn( Expression anExpression, std::string anAlias )
// {
// 	columns.push_back( anExpression.to_sql() + ( anAlias.empty() ? "" : (std::string(" AS ") + anAlias) ) );
// 	return *this;
// }

// SimpleSelectStatement& SimpleSelectStatement::addWhere( Expression filter )
// {
// 	where_expr = filter;
// 	return *this;
// }

// SimpleSelectStatement& SimpleSelectStatement::addGroup( Expression group_expr )
// {
// 	group_terms.push_back( group_expr.to_sql() );
// 	return *this;
// }

// SimpleSelectStatement& SimpleSelectStatement::addHaving( Expression filter )
// {
// 	having_expr = filter;
// 	return *this;
// }


// SimpleSelectStatement& SimpleSelectStatement::addOrderingTerm( Expression anExpression, bool isAscending, std::string coll_name )
// {
// 	ordering_terms.push_back( anExpression.to_sql() + ( coll_name.empty() ? "" : std::string(" COLLATE ") + coll_name ) + (!isAscending ? " DESC" : "" ) );
// 	return *this;
// }

// SimpleSelectStatement& SimpleSelectStatement::addLimit( int limit, int offset )
// {
// 	limits = std::pair<int,int>( limit, offset );
// 	return *this;
// }

// std::string SimpleSelectStatement::to_sql() const
// {
// 	std::string result = std::string( "SELECT " );

// 	auto fold = [](std::string collector, std::string item ) { return std::move(collector) + ", " + item; };

// 	if( columns.empty() )
// 		result += "*";
// 	else
// 		result += std::accumulate( std::next( columns.begin() ), columns.end(), columns[0], fold );

// 	result += " FROM " + m_table_name;

// 	if( ! where_expr.is_equal( EXPR_TRUE ) )
// 		result += " WHERE " + where_expr.to_sql();

// 	if( ! group_terms.empty() ) {
// 		result += " GROUP BY " + std::accumulate( std::next( group_terms.begin() ), group_terms.end(), group_terms[0], fold );

// 		if( ! having_expr.is_equal(EXPR_TRUE) )
// 			result += " HAVING " + having_expr.to_sql();
// 	}

// 	if( ! ordering_terms.empty() )
// 		result += " ORDER BY " + std::accumulate( std::next( ordering_terms.begin() ), ordering_terms.end(), ordering_terms[0], fold );

// 	if( limits.first ) {
// 		result += " LIMIT " + std::to_string(limits.first);
// 		if( limits.second )
// 			result += " OFFSET " + std::to_string(limits.second);
// 	}

// 	result += ';';

// 	return result;
// }


