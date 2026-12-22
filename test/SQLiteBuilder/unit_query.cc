/*
 * unit_query.cc Copyright 2026 Alwin Leerling dna.leerling@gmail.com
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

#include <gtest/gtest.h>

 #include "sqlitebuilder.h"

//  /**
//  * Test class SingleSource
//  */
// TEST( SQLiteSingleSourceTest, NoTableNameTest )
// {
//     try {
//         SingleSource("");
// 		FAIL() << "Exception should have occurred";
//     }
//     catch( StatementError& e ) {
//         EXPECT_EQ( std::string( "*** Error occurred: SingleSource invalid without a source name"), e.details() );
//     }
// }

// TEST( SQLiteSingleSourceTest, SimpleTableNameTest )
// {
// 	SingleSource source( "persons" );

// 	EXPECT_EQ( std::string( "persons"), std::string(source) );
// }

// TEST( SQLiteSingleSourceTest, TableNameWithDBTest )
// {
// 	SingleSource source( "persons", "thedb" );

// 	EXPECT_EQ( std::string( "thedb.persons"), std::string(source) );
// }

// TEST( SQLiteSingleSourceTest, SelectStmtTest )
// {
// 	SelectStatement stmt( SelectCore( SingleSource( "people" ) ) );

// 	SingleSource source( stmt);

// 	EXPECT_EQ( std::string( "SELECT * FROM people;"), std::string(source) );
// }

// TEST( SQLiteSingleSourceTest, AliasTest )
// {
// 	SingleSource source( "persons" );

// 	source.setAlias( "employee" );

// 	EXPECT_EQ( std::string( "persons AS employee"), std::string(source) );
// }

// TEST( SQLiteSingleSourceTest, IndexTest )
// {
// 	SingleSource source( "persons" );

// 	source.indexBy( "idx" );

// 	EXPECT_EQ( std::string( "persons INDEXED BY idx"), std::string(source) );
// }

// TEST( SQLiteSingleSourceTest, ClearAliasTest )
// {
// 	SingleSource source( "persons" );

// 	source.setAlias( "employee" );
// 	source.setAlias( "" );

// 	EXPECT_EQ( std::string( "persons"), std::string(source) );
// }

// TEST( SQLiteSingleSourceTest, ClearIndexTest )
// {
// 	SingleSource source( "persons" );

// 	source.indexBy( "idx" );
// 	source.indexBy( "" );

// 	EXPECT_EQ( std::string( "persons"), std::string(source) );
// }

// TEST( SQLiteSingleSourceTest, Tempory1 )
// {
// 	EXPECT_EQ(
// 		std::string( "thedb.persons AS employee INDEXED BY idx" ),
// 		std::string( SingleSource( "persons", "thedb" )
// 			.setAlias( "employee" )
// 			.indexBy( "idx" ) )

// 	);
// }

// // TEST( SQLiteSingleSourceTest, Tempory2 )
// // {
// // 	SelectStatement stmt( SelectCore(SingleSource( "people" )) );

// // 	EXPECT_EQ(
// // 		std::string( "SELECT * FROM people AS employee" ),
// // 		std::string( SingleSource( stmt )
// // 			.setAlias( "employee" )
// // 			.indexBy( "idx" ) )
// // 	);
// // }

// /**
//  * Test class SingleJoinSource
//  */
// TEST( SQLiteSingleJoinSourceTest, ConstructionTest)
// {
// 	SingleSource aSource( "table" );

// 	SingleJoinSource stmt( aSource );

// 	EXPECT_EQ( std::string( ", table"),  std::string( stmt ) );
// }

// TEST( SQLiteSingleJoinSourceTest, InnerJoinTest )
// {
// 	SingleSource aSource( "table" );
// 	EXPECT_EQ( std::string( " INNER JOIN table"),  std::string( SingleJoinSource(aSource, SingleJoinSource::INNER_JOIN) ) );
// }

// TEST( SQLiteSingleJoinSourceTest, LeftJoinTest )
// {
// 	SingleSource aSource( "table" );
// 	EXPECT_EQ( std::string( " LEFT JOIN table"),  std::string( SingleJoinSource(aSource, SingleJoinSource::LEFT_JOIN) ) );
// }

// TEST( SQLiteSingleJoinSourceTest, OuterJoinTest )
// {
// 	SingleSource aSource( "table" );
// 	EXPECT_EQ( std::string( " OUTER JOIN table"),  std::string( SingleJoinSource(aSource, SingleJoinSource::OUTER_JOIN) ) );
// }

// TEST( SQLiteSingleJoinSourceTest, LeftOuterJoinTest )
// {
// 	SingleSource aSource( "table" );
// 	EXPECT_EQ( std::string( " LEFT OUTER JOIN table"),  std::string( SingleJoinSource(aSource, SingleJoinSource::LEFT_OUTER_JOIN) ) );
// }

// TEST( SQLiteSingleJoinSourceTest, ExpressionConstraint )
// {
// 	SingleSource aSource( "table" );

// 	SingleJoinSource stmt( aSource );

// 	stmt.AddConstraint( Expression( Expression("lastname") == Expression("'Jones'")) );

// 	EXPECT_EQ( std::string( ", table ON (lastname) == ('Jones')"),  std::string(stmt) );
// }

// TEST( SQLiteSingleJoinSourceTest, ColumnConstraint )
// {
// 	SingleSource aSource( "table" );

// 	SingleJoinSource stmt( aSource );

// 	std::vector<std::string> columns;

// 	columns.push_back( "lastname" );
// 	columns.push_back( "firstname" );

// 	stmt.AddConstraint( columns );

// 	EXPECT_EQ( std::string( ", table USING ( lastname, firstname )"),  std::string(stmt) );
// }

// /**
//  * Test class SelectCore
//  */
// TEST( SQLiteSelectCoreTest, InvalidConstructionTest)
// {
//     try {
//         SelectCore(SingleSource( "" ));
// 		FAIL() << "Exception should have occurred";
//     }
//     catch( StatementError& e ) {
//         EXPECT_EQ( std::string( "*** Error occurred: SingleSource invalid without a source name"), e.details() );
//     }
// }

// TEST( SQLiteSelectCoreTest, SimpleConstructionTest )
// {
// 	EXPECT_EQ( std::string( "SELECT * FROM table" ), std::string( SelectCore( SingleSource( "table" ) ) ) );
// }

// TEST( SQLiteSelectCoreTest, AddResultColumn )
// {
// 	SelectCore stmt( SingleSource( "table" ) );

// 	stmt.addColumn( std::string("firstname") );

// 	EXPECT_EQ( std::string( "SELECT firstname FROM table" ), std::string( stmt ) );
// }

// TEST( SQLiteSelectCoreTest, AddResultColumns )
// {
// 	SelectCore stmt( SingleSource( "table" ) );

// 	stmt.addColumn( std::string("firstname") );
// 	stmt.addColumn( std::string("lastname") );
// 	stmt.addColumn( std::string("age") );

// 	EXPECT_EQ( std::string( "SELECT firstname, lastname, age FROM table" ), std::string( stmt ) );
// }

// TEST( SQLiteSelectCoreTest, AddJoinSource )
// {
// 	SelectCore stmt( SingleSource( "table" ) );

// 	SingleSource newSource( "persons" );
// 	stmt.add( SingleJoinSource( newSource ) );

// 	EXPECT_EQ( std::string( "SELECT * FROM table, persons" ), std::string( stmt ) );
// }

// TEST( SQLiteSelectCoreTest, AddJoinSources )
// {
// 	SelectCore stmt( SingleSource( "table" ) );

// 	SingleSource newSource( "persons" );
// 	stmt.add( SingleJoinSource( newSource, SingleJoinSource::LEFT_JOIN ) );

// 	SingleSource newSource2( "employees" );
// 	stmt.add( SingleJoinSource( newSource2, SingleJoinSource::INNER_JOIN ) );

// 	EXPECT_EQ( std::string( "SELECT * FROM table LEFT JOIN persons INNER JOIN employees" ), std::string( stmt ) );
// }

// TEST( SQLiteSelectCoreTest, AddOrderingTerm )
// {
// 	SelectCore stmt( SingleSource( "table" ) );

// 	stmt.addOrderingTerm( "OrderTerm" );

// 	EXPECT_EQ( std::string( "SELECT * FROM table GROUP BY OrderTerm" ), std::string( stmt ) );
// }

// TEST( SQLiteSelectCoreTest, AddOrderingTerms )
// {
// 	SelectCore stmt( SingleSource( "table" ) );

// 	stmt.addOrderingTerm( "OrderTerm" );
// 	stmt.addOrderingTerm( "Another" );

// 	EXPECT_EQ( std::string( "SELECT * FROM table GROUP BY OrderTerm, Another" ), std::string( stmt ) );
// }

// TEST( SQLiteSelectCoreTest, AddWhereClause )
// {
// 	SelectCore stmt( SingleSource( "table" ) );

// 	stmt.addWhere( Expression("lastname") == Expression("'Jones'") );

// 	EXPECT_EQ( std::string( "SELECT * FROM table WHERE (lastname) == ('Jones')" ), std::string( stmt ) );
// }

// TEST( SQLiteSelectCoreTest, AddHavingWithOrderingTermClause )
// {
// 	SelectCore stmt( SingleSource( "table" ) );

// 	stmt.addOrderingTerm( "OrderTerm" );
// 	stmt.addHaving( Expression("lastname") == Expression("'Jones'") );

// 	EXPECT_EQ( std::string( "SELECT * FROM table GROUP BY OrderTerm HAVING (lastname) == ('Jones')" ), std::string( stmt ) );
// }

// TEST( SQLiteSelectCoreTest, AddHavingWithoutOrderingTermClause )
// {
// 	SelectCore stmt( SingleSource( "table" ) );

// 	stmt.addHaving( Expression("lastname") == Expression("'Jones'") );

// 	EXPECT_EQ( std::string( "SELECT * FROM table" ), std::string( stmt ) );
// }


// /**
//  * Test class SelectStatement
//  */
// TEST( SelectStatements, without_a_table_name_will_throw )
// {
//     EXPECT_THROW( SelectStatement( SelectCore(SingleSource( "" )) ),  StatementError );
// }

// TEST( SelectStatements, SimpleConstructionTest )
// {
// 	SelectStatement stmt( SelectCore(SingleSource( "table" )) );

// 	EXPECT_EQ( std::string( "SELECT * FROM table;" ), stmt.get_sql() );
// }

// TEST( SelectStatements, ExtraSelectCoreTest )
// {
// 	SelectStatement stmt( SelectCore(SingleSource( "table" )) );

// 	stmt.add( SelectCore( SingleSource( "person" ) ), SelectStatement::UNION );

// 	EXPECT_EQ( std::string( "SELECT * FROM table UNION SELECT * FROM person;" ), stmt.get_sql() );
// }

// TEST( SelectStatements, MultipleSelectCoresTest )
// {
// 	SelectStatement stmt( SelectCore(SingleSource( "table" )) );

// 	stmt.add( SelectCore( SingleSource( "person" ) ), SelectStatement::UNION );
// 	stmt.add( SelectCore( SingleSource( "person2" ) ), SelectStatement::UNIONALL );
// 	stmt.add( SelectCore( SingleSource( "person3" ) ), SelectStatement::INTERSECT );
// 	stmt.add( SelectCore( SingleSource( "person4" ) ), SelectStatement::EXCEPT );

// 	EXPECT_EQ( std::string( "SELECT * FROM table UNION SELECT * FROM person UNION ALL SELECT * FROM person2 INTERSECT SELECT * FROM person3 EXCEPT SELECT * FROM person4;" ), stmt.get_sql() );
// }

// TEST( SelectStatements, SingleOrderingTermTest )
// {
// 	SelectStatement stmt( SelectCore( SingleSource("table") ) );

// 	stmt.addOrderingTerm( "lastname" );

// 	EXPECT_EQ( std::string( "SELECT * FROM table ORDER BY lastname;" ), stmt.get_sql() );
// }

// TEST( SelectStatements, MultipleOrderingTermTest )
// {
// 	SelectStatement stmt( SelectCore( SingleSource("table") ) );

// 	stmt.addOrderingTerm( "lastname" );
// 	stmt.addOrderingTerm( "age" );

// 	EXPECT_EQ( std::string( "SELECT * FROM table ORDER BY lastname, age;" ), stmt.get_sql() );
// }

// TEST( SelectStatements, AddLimitTest )
// {
// 	SelectStatement stmt( SelectCore(SingleSource("table")) );

// 	stmt.add( 30 );

// 	EXPECT_EQ( std::string( "SELECT * FROM table LIMIT 30;" ), stmt.get_sql() );
// }

// TEST( SelectStatements, AddLimitAndOffsetTest )
// {
// 	SelectStatement stmt( SelectCore(SingleSource("table")) );

// 	stmt.add( 30, 50 );

// 	EXPECT_EQ( std::string( "SELECT * FROM table LIMIT 30 OFFSET 50;" ), stmt.get_sql() );
// }

// TEST( SelectStatements, TemporyTest )
// {
// 	EXPECT_EQ( std::string( "SELECT * FROM table UNION SELECT * FROM person ORDER BY lastname, age LIMIT 30 OFFSET 50;" ),
// 						SelectStatement( SelectCore(SingleSource("table")) )
// 							.add( SelectCore( SingleSource("person") ), SelectStatement::UNION )
// 							.add( 30, 50)
// 							.addOrderingTerm( "lastname" )
// 							.addOrderingTerm( "age" )
// 							.get_sql() );
// }

// /**
//  * Test class SimpleSelectStatement
//  */

// TEST( SQLiteSimpleSelectTest, NoTableNameTest)
// {
//     try {
//         SimpleSelectStatement( "" );
// 		FAIL() << "Exception should have occurred";
//     }
//     catch( StatementError& e ) {
//         EXPECT_EQ( std::string( "*** Error occurred: SimpleSelectStatement invalid without a source name"), e.details() );
//     }
// }

// TEST( SQLiteSimpleSelectTest, SimpleConstructionTest )
// {
// 	SimpleSelectStatement stmt( "table" );

// 	EXPECT_EQ( std::string( "SELECT * FROM table;" ), stmt.get_sql() );
// }

// TEST( SQLiteSimpleSelectTest, TableAliasTest )
// {
// 	SimpleSelectStatement stmt( "table", "", "an_alias" );

// 	EXPECT_EQ( std::string( "SELECT * FROM table AS an_alias;" ), stmt.get_sql() );
// }

// TEST( SQLiteSimpleSelectTest, OneColumnTest )
// {
// 	SimpleSelectStatement stmt( "table" );

// 	stmt.addColumn("name");

// 	EXPECT_EQ( std::string( "SELECT name FROM table;" ), stmt.get_sql() );
// }

// TEST( SQLiteSimpleSelectTest, MultipleColumnTest )
// {
// 	SimpleSelectStatement stmt( "table" );

// 	stmt.addColumn("last_name");
// 	stmt.addColumn("first_name");
// 	stmt.addColumn("age");

// 	EXPECT_EQ( std::string( "SELECT last_name, first_name, age FROM table;" ), stmt.get_sql() );
// }

// TEST( SQLiteSimpleSelectTest, FilterTest )
// {
// 	SimpleSelectStatement stmt( "table" );

// 	Expression expr = Expression( Expression("lastname") == "\"jones\"") && Expression( Expression("age") <= 40 );

// 	stmt.addWhere( expr );

// 	EXPECT_EQ( std::string( "SELECT * FROM table WHERE ((lastname) == (\"jones\")) and ((age) <= (40));" ), stmt.get_sql() );
// }


// TEST( SQLiteSimpleSelectTest, GroupByTest )
// {
// 	SimpleSelectStatement stmt( "table" );

// 	stmt.addGroup( "lastname" );
// 	stmt.addGroup( "age" );

// 	stmt.addHaving( Expression( "lastname" ) == "\"Jones\"" );

// 	EXPECT_EQ( std::string( "SELECT * FROM table GROUP BY lastname, age HAVING (lastname) == (\"Jones\");" ), stmt.get_sql() );
// }


// TEST( SQLiteSimpleSelectTest, SingleOrderingTermTest )
// {
// 	SimpleSelectStatement stmt( "table" );

// 	stmt.addOrderingTerm( "lastname" );

// 	EXPECT_EQ( std::string( "SELECT * FROM table ORDER BY lastname;" ), stmt.get_sql() );
// }

// TEST( SQLiteSimpleSelectTest, MultipleOrderingTermTest )
// {
// 	SimpleSelectStatement stmt( "table" );

// 	stmt.addColumn("last_name");
// 	stmt.addColumn("first_name");
// 	stmt.addColumn("age");

// 	stmt.addOrderingTerm( "lastname" );
// 	stmt.addOrderingTerm( "age" );

// 	EXPECT_EQ( std::string( "SELECT last_name, first_name, age FROM table ORDER BY lastname, age;" ), stmt.get_sql() );
// }

// TEST( SQLiteSimpleSelectTest, AddLimitTest )
// {
// 	SimpleSelectStatement stmt( "table" );

// 	stmt.addLimit( 30 );

// 	EXPECT_EQ( std::string( "SELECT * FROM table LIMIT 30;" ), stmt.get_sql() );
// }

// TEST( SQLiteSimpleSelectTest, AddLimitAndOffsetTest )
// {
// 	SimpleSelectStatement stmt( "table" );

// 	stmt.addLimit( 30, 50 );

// 	EXPECT_EQ( std::string( "SELECT * FROM table LIMIT 30 OFFSET 50;" ), stmt.get_sql() );
// }

// TEST( SQLiteSimpleSelectTest, TemporyTest )
// {
// 	EXPECT_EQ( std::string( "SELECT * FROM table ORDER BY lastname, age LIMIT 30 OFFSET 50;" ),
// 						SimpleSelectStatement( "table" )
// 							.addLimit( 30, 50)
// 							.addOrderingTerm( "lastname" )
// 							.addOrderingTerm( "age" )
// 							.get_sql() );
// }


// , std::string alias = "alias", std::string index = "index" sqlite_


TEST( UnitTableSource, can_produce_a_simple_name ) { EXPECT_EQ( TableSource( "people" ).get_sql(), "people" ); }
TEST( UnitTableSource, rejects_an_empty_name ) { EXPECT_THROW( TableSource( "" ).get_sql(), std::runtime_error ); }
TEST( UnitTableSource, rejects_a_reserved_name ) { EXPECT_THROW( TableSource( "sqlite_people" ).get_sql(), std::runtime_error ); }
TEST( UnitTableSource, takes_main_as_schema_name ) { EXPECT_EQ( TableSource( "people", "main" ).get_sql(), "main.people" ); }
TEST( UnitTableSource, takes_temp_as_schema_name ) { EXPECT_EQ( TableSource( "people", "temp" ).get_sql(), "temp.people" ); }
TEST( UnitTableSource, rejects_invalid_schema_name ) { EXPECT_THROW( TableSource( "people", "invalid" ).get_sql(), std::runtime_error ); }
TEST( UnitTableSource, can_have_an_alias ) { EXPECT_EQ( TableSource( "people", "", "alias" ).get_sql(), "people AS alias" ); }
TEST( UnitTableSource, can_be_indexed ) { EXPECT_EQ( TableSource( "people", "", "", "index" ).get_sql(), "people INDEXED BY index" ); }
TEST( UnitTableSource, an_alias_can_be_added ) { EXPECT_EQ( TableSource( "people" ).setAlias("alias").get_sql(), "people AS alias" ); }
TEST( UnitTableSource, an_index_can_be_added ) { EXPECT_EQ( TableSource( "people" ).setIndexName("index").get_sql(), "people INDEXED BY index" ); }
TEST( UnitTableSource, can_produce_a_complete_name ) { EXPECT_EQ( TableSource( "people", "main", "alias", "index" ).get_sql(), "main.people AS alias INDEXED BY index" ); }
TEST( UnitTableSource, an_index_can_be_overwritten ) { EXPECT_EQ( TableSource( "people", "", "", "org_index" ).setIndexName("index").get_sql(), "people INDEXED BY index" ); }
TEST( UnitTableSource, an_alias_can_be_overwritten ) { EXPECT_EQ( TableSource( "people", "", "org_alias" ).setAlias("alias").get_sql(), "people AS alias" ); }


/**
 * 	JoinSource( const TableSource& table_source, eJoinTypes type, const std::string& column_name )
	JoinSource( const TableSource& table_source, const Expression& expr )

	JoinSource& add_column( const std::string& column_name ) { if( !column_names.empty() ) column_names.emplace_back( column_name ); return *this; }

 */

TEST( UnitJoinSource, can_construct_a_simple_joinsource ) {	EXPECT_EQ( JoinSource( TableSource("people") ).get_sql(), ", people" ); }

TEST( UnitJoinSource, can_construct_an_on_constraint )
{
	EXPECT_EQ(
		JoinSource( TableSource("people"), Expression( Expression("people.name") == Expression("Joe Blog") ) ).get_sql(),
		"INNER JOIN people ON (people.name) == (Joe Blog)"
	);
}

TEST( UnitJoinSource, can_construct_a_using_constraint )
{
	// EXPECT_EQ(
	// 	JoinConstraint( std::string("col1") )
	// 		.get_sql(),
	// 	"USING ( col1 )"
	// );
}

TEST( UnitJoinSource, can_add_column_to_a_using_constraint )
{
	// EXPECT_EQ(
	// 	JoinConstraint( std::string("col1") )
	// 		.add_column( "col2" )
	// 		.get_sql(),
	// 	"USING ( col1, col2 )"
	// );
}

TEST( UnitJoinSource, add_column_to_an_on_constraint_is_ignored )
{
	// EXPECT_EQ(
	// 	JoinConstraint( EXPR_TRUE )
	// 		.add_column( "col2" )
	// 		.get_sql(),
	// 	"ON TRUE"
	// );
}