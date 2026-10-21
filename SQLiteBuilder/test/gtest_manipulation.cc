/*
 * gtest_manipulation.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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

/**
	Classes tested:
		InsertStatement
		SelectStatement
		SimpleSelectStatement
		UpdateStatement
		DeleteStatement
 **/

 #include "../src/SQLiteBuilder.h"

#include <cstdio>

using namespace std;

TEST( InsertStatements, without_a_table_name_will_throw )
{
    EXPECT_THROW( InsertStatement(""), StatementError );
}

TEST( InsertStatements, without_values_will_insert_defaults )
{
	EXPECT_EQ( InsertStatement( "persons" ).get_sql(), string("INSERT INTO persons DEFAULT VALUES;") );
}

TEST( InsertStatements, will_add_a_database_name )
{
	EXPECT_EQ( InsertStatement( "persons", "TheDB" ).get_sql(), string("INSERT INTO TheDB.persons DEFAULT VALUES;") );
}

TEST( InsertStatements, will_decode_assignments_into_values )
{
	InsertStatement stmt( "persons" );

	stmt.addAssignment( "firstname", "'Joe'" );
	stmt.addAssignment( "lastname", "'Blog'" );

	EXPECT_EQ( stmt.get_sql(), string("INSERT INTO persons ( firstname, lastname ) VALUES ( 'Joe', 'Blog' );") );
}

TEST( InsertStatements, can_assign_named_parameters )
{
	InsertStatement stmt( "persons" );

	stmt.addAssignment( "firstname", ":first" );
	stmt.addAssignment( "lastname", ":second" );

	EXPECT_EQ( stmt.get_sql(), string("INSERT INTO persons ( firstname, lastname ) VALUES ( :first, :second );") );
}

TEST( InsertStatements, can_be_build_from_select_statement )
{
	InsertStatement stmt( "persons" );

	SelectCore selector( SingleSource( "other" ) );

	stmt.setSelectStatement( selector );

	EXPECT_EQ( stmt.get_sql(), string("INSERT INTO persons SELECT * FROM other;") );
}

TEST( InsertStatements, can_encode_conflict_resolution_information )
{
	InsertStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	stmt.setConflictResolution( eConflictResolution::REPLACE );

	EXPECT_EQ( stmt.get_sql(), string("INSERT OR REPLACE INTO persons ( firstname, lastname ) VALUES ( 'Joe', 'Blog' );") );
}

TEST( InsertStatements, can_be_constructed_using_builder_pattern )
{
	EXPECT_EQ( InsertStatement( "persons" )
					.addAssignment( "firstname", Expression("'Joe'") )
					.addAssignment( "lastname", "'Blog'" )
					.setConflictResolution( eConflictResolution::FAIL )
					.get_sql(),
				string("INSERT OR FAIL INTO persons ( firstname, lastname ) VALUES ( 'Joe', 'Blog' );") );

	EXPECT_EQ( InsertStatement( "persons" )
					.setSelectStatement( SelectCore( SingleSource( "other" ) ) )
					.setConflictResolution( eConflictResolution::FAIL )
					.get_sql(),
				string("INSERT OR FAIL INTO persons SELECT * FROM other;") );
}


/**
 * Test class SingleSource
 */
TEST( SQLiteSingleSourceTest, NoTableNameTest )
{
    try {
        SingleSource("");
		FAIL() << "Exception should have occurred";
    }
    catch( StatementError& e ) {
        EXPECT_EQ( string( "*** Error occurred: SingleSource invalid without a source name"), e.details() );
    }
}

TEST( SQLiteSingleSourceTest, SimpleTableNameTest )
{
	SingleSource source( "persons" );

	EXPECT_EQ( string( "persons"), string(source) );
}

TEST( SQLiteSingleSourceTest, TableNameWithDBTest )
{
	SingleSource source( "persons", "thedb" );

	EXPECT_EQ( string( "thedb.persons"), string(source) );
}

TEST( SQLiteSingleSourceTest, SelectStmtTest )
{
	SelectStatement stmt( SelectCore( SingleSource( "people" ) ) );

	SingleSource source( stmt);

	EXPECT_EQ( string( "SELECT * FROM people;"), string(source) );
}

TEST( SQLiteSingleSourceTest, AliasTest )
{
	SingleSource source( "persons" );

	source.setAlias( "employee" );

	EXPECT_EQ( string( "persons AS employee"), string(source) );
}

TEST( SQLiteSingleSourceTest, IndexTest )
{
	SingleSource source( "persons" );

	source.indexBy( "idx" );

	EXPECT_EQ( string( "persons INDEXED BY idx"), string(source) );
}

TEST( SQLiteSingleSourceTest, ClearAliasTest )
{
	SingleSource source( "persons" );

	source.setAlias( "employee" );
	source.setAlias( "" );

	EXPECT_EQ( string( "persons"), string(source) );
}

TEST( SQLiteSingleSourceTest, ClearIndexTest )
{
	SingleSource source( "persons" );

	source.indexBy( "idx" );
	source.indexBy( "" );

	EXPECT_EQ( string( "persons"), string(source) );
}

TEST( SQLiteSingleSourceTest, Tempory1 )
{
	EXPECT_EQ(
		string( "thedb.persons AS employee INDEXED BY idx" ),
		string( SingleSource( "persons", "thedb" )
			.setAlias( "employee" )
			.indexBy( "idx" ) )

	);
}

// TEST( SQLiteSingleSourceTest, Tempory2 )
// {
// 	SelectStatement stmt( SelectCore(SingleSource( "people" )) );

// 	EXPECT_EQ(
// 		string( "SELECT * FROM people AS employee" ),
// 		string( SingleSource( stmt )
// 			.setAlias( "employee" )
// 			.indexBy( "idx" ) )
// 	);
// }

/**
 * Test class SingleJoinSource
 */
TEST( SQLiteSingleJoinSourceTest, ConstructionTest)
{
	SingleSource aSource( "table" );

	SingleJoinSource stmt( aSource );

	EXPECT_EQ( string( ", table"),  string( stmt ) );
}

TEST( SQLiteSingleJoinSourceTest, InnerJoinTest )
{
	SingleSource aSource( "table" );
	EXPECT_EQ( string( " INNER JOIN table"),  string( SingleJoinSource(aSource, SingleJoinSource::INNER_JOIN) ) );
}

TEST( SQLiteSingleJoinSourceTest, LeftJoinTest )
{
	SingleSource aSource( "table" );
	EXPECT_EQ( string( " LEFT JOIN table"),  string( SingleJoinSource(aSource, SingleJoinSource::LEFT_JOIN) ) );
}

TEST( SQLiteSingleJoinSourceTest, OuterJoinTest )
{
	SingleSource aSource( "table" );
	EXPECT_EQ( string( " OUTER JOIN table"),  string( SingleJoinSource(aSource, SingleJoinSource::OUTER_JOIN) ) );
}

TEST( SQLiteSingleJoinSourceTest, LeftOuterJoinTest )
{
	SingleSource aSource( "table" );
	EXPECT_EQ( string( " LEFT OUTER JOIN table"),  string( SingleJoinSource(aSource, SingleJoinSource::LEFT_OUTER_JOIN) ) );
}

TEST( SQLiteSingleJoinSourceTest, ExpressionConstraint )
{
	SingleSource aSource( "table" );

	SingleJoinSource stmt( aSource );

	stmt.AddConstraint( Expression( Expression("lastname") == Expression("'Jones'")) );

	EXPECT_EQ( string( ", table ON (lastname) == ('Jones')"),  string(stmt) );
}

TEST( SQLiteSingleJoinSourceTest, ColumnConstraint )
{
	SingleSource aSource( "table" );

	SingleJoinSource stmt( aSource );

	vector<string> columns;

	columns.push_back( "lastname" );
	columns.push_back( "firstname" );

	stmt.AddConstraint( columns );

	EXPECT_EQ( string( ", table USING ( lastname, firstname )"),  string(stmt) );
}

/**
 * Test class SelectCore
 */
TEST( SQLiteSelectCoreTest, InvalidConstructionTest)
{
    try {
        SelectCore(SingleSource( "" ));
		FAIL() << "Exception should have occurred";
    }
    catch( StatementError& e ) {
        EXPECT_EQ( string( "*** Error occurred: SingleSource invalid without a source name"), e.details() );
    }
}

TEST( SQLiteSelectCoreTest, SimpleConstructionTest )
{
	EXPECT_EQ( string( "SELECT * FROM table" ), string( SelectCore( SingleSource( "table" ) ) ) );
}

TEST( SQLiteSelectCoreTest, AddResultColumn )
{
	SelectCore stmt( SingleSource( "table" ) );

	stmt.addColumn( string("firstname") );

	EXPECT_EQ( string( "SELECT firstname FROM table" ), string( stmt ) );
}

TEST( SQLiteSelectCoreTest, AddResultColumns )
{
	SelectCore stmt( SingleSource( "table" ) );

	stmt.addColumn( string("firstname") );
	stmt.addColumn( string("lastname") );
	stmt.addColumn( string("age") );

	EXPECT_EQ( string( "SELECT firstname, lastname, age FROM table" ), string( stmt ) );
}

TEST( SQLiteSelectCoreTest, AddJoinSource )
{
	SelectCore stmt( SingleSource( "table" ) );

	SingleSource newSource( "persons" );
	stmt.add( SingleJoinSource( newSource ) );

	EXPECT_EQ( string( "SELECT * FROM table, persons" ), string( stmt ) );
}

TEST( SQLiteSelectCoreTest, AddJoinSources )
{
	SelectCore stmt( SingleSource( "table" ) );

	SingleSource newSource( "persons" );
	stmt.add( SingleJoinSource( newSource, SingleJoinSource::LEFT_JOIN ) );

	SingleSource newSource2( "employees" );
	stmt.add( SingleJoinSource( newSource2, SingleJoinSource::INNER_JOIN ) );

	EXPECT_EQ( string( "SELECT * FROM table LEFT JOIN persons INNER JOIN employees" ), string( stmt ) );
}

TEST( SQLiteSelectCoreTest, AddOrderingTerm )
{
	SelectCore stmt( SingleSource( "table" ) );

	stmt.addOrderingTerm( "OrderTerm" );

	EXPECT_EQ( string( "SELECT * FROM table GROUP BY OrderTerm" ), string( stmt ) );
}

TEST( SQLiteSelectCoreTest, AddOrderingTerms )
{
	SelectCore stmt( SingleSource( "table" ) );

	stmt.addOrderingTerm( "OrderTerm" );
	stmt.addOrderingTerm( "Another" );

	EXPECT_EQ( string( "SELECT * FROM table GROUP BY OrderTerm, Another" ), string( stmt ) );
}

TEST( SQLiteSelectCoreTest, AddWhereClause )
{
	SelectCore stmt( SingleSource( "table" ) );

	stmt.addWhere( Expression("lastname") == Expression("'Jones'") );

	EXPECT_EQ( string( "SELECT * FROM table WHERE (lastname) == ('Jones')" ), string( stmt ) );
}

TEST( SQLiteSelectCoreTest, AddHavingWithOrderingTermClause )
{
	SelectCore stmt( SingleSource( "table" ) );

	stmt.addOrderingTerm( "OrderTerm" );
	stmt.addHaving( Expression("lastname") == Expression("'Jones'") );

	EXPECT_EQ( string( "SELECT * FROM table GROUP BY OrderTerm HAVING (lastname) == ('Jones')" ), string( stmt ) );
}

TEST( SQLiteSelectCoreTest, AddHavingWithoutOrderingTermClause )
{
	SelectCore stmt( SingleSource( "table" ) );

	stmt.addHaving( Expression("lastname") == Expression("'Jones'") );

	EXPECT_EQ( string( "SELECT * FROM table" ), string( stmt ) );
}


/**
 * Test class SelectStatement
 */
TEST( SelectStatements, without_a_table_name_will_throw )
{
    EXPECT_THROW( SelectStatement( SelectCore(SingleSource( "" )) ),  StatementError );
}

TEST( SelectStatements, SimpleConstructionTest )
{
	SelectStatement stmt( SelectCore(SingleSource( "table" )) );

	EXPECT_EQ( string( "SELECT * FROM table;" ), stmt.get_sql() );
}

TEST( SelectStatements, ExtraSelectCoreTest )
{
	SelectStatement stmt( SelectCore(SingleSource( "table" )) );

	stmt.add( SelectCore( SingleSource( "person" ) ), SelectStatement::UNION );

	EXPECT_EQ( string( "SELECT * FROM table UNION SELECT * FROM person;" ), stmt.get_sql() );
}

TEST( SelectStatements, MultipleSelectCoresTest )
{
	SelectStatement stmt( SelectCore(SingleSource( "table" )) );

	stmt.add( SelectCore( SingleSource( "person" ) ), SelectStatement::UNION );
	stmt.add( SelectCore( SingleSource( "person2" ) ), SelectStatement::UNIONALL );
	stmt.add( SelectCore( SingleSource( "person3" ) ), SelectStatement::INTERSECT );
	stmt.add( SelectCore( SingleSource( "person4" ) ), SelectStatement::EXCEPT );

	EXPECT_EQ( string( "SELECT * FROM table UNION SELECT * FROM person UNION ALL SELECT * FROM person2 INTERSECT SELECT * FROM person3 EXCEPT SELECT * FROM person4;" ), stmt.get_sql() );
}

TEST( SelectStatements, SingleOrderingTermTest )
{
	SelectStatement stmt( SelectCore( SingleSource("table") ) );

	stmt.addOrderingTerm( "lastname" );

	EXPECT_EQ( string( "SELECT * FROM table ORDER BY lastname;" ), stmt.get_sql() );
}

TEST( SelectStatements, MultipleOrderingTermTest )
{
	SelectStatement stmt( SelectCore( SingleSource("table") ) );

	stmt.addOrderingTerm( "lastname" );
	stmt.addOrderingTerm( "age" );

	EXPECT_EQ( string( "SELECT * FROM table ORDER BY lastname, age;" ), stmt.get_sql() );
}

TEST( SelectStatements, AddLimitTest )
{
	SelectStatement stmt( SelectCore(SingleSource("table")) );

	stmt.add( 30 );

	EXPECT_EQ( string( "SELECT * FROM table LIMIT 30;" ), stmt.get_sql() );
}

TEST( SelectStatements, AddLimitAndOffsetTest )
{
	SelectStatement stmt( SelectCore(SingleSource("table")) );

	stmt.add( 30, 50 );

	EXPECT_EQ( string( "SELECT * FROM table LIMIT 30 OFFSET 50;" ), stmt.get_sql() );
}

TEST( SelectStatements, TemporyTest )
{
	EXPECT_EQ( string( "SELECT * FROM table UNION SELECT * FROM person ORDER BY lastname, age LIMIT 30 OFFSET 50;" ),
						SelectStatement( SelectCore(SingleSource("table")) )
							.add( SelectCore( SingleSource("person") ), SelectStatement::UNION )
							.add( 30, 50)
							.addOrderingTerm( "lastname" )
							.addOrderingTerm( "age" )
							.get_sql() );
}

/**
 * Test class SimpleSelectStatement
 */

TEST( SQLiteSimpleSelectTest, NoTableNameTest)
{
    try {
        SimpleSelectStatement( "" );
		FAIL() << "Exception should have occurred";
    }
    catch( StatementError& e ) {
        EXPECT_EQ( string( "*** Error occurred: SimpleSelectStatement invalid without a source name"), e.details() );
    }
}

TEST( SQLiteSimpleSelectTest, SimpleConstructionTest )
{
	SimpleSelectStatement stmt( "table" );

	EXPECT_EQ( string( "SELECT * FROM table;" ), stmt.get_sql() );
}

TEST( SQLiteSimpleSelectTest, TableAliasTest )
{
	SimpleSelectStatement stmt( "table", "", "an_alias" );

	EXPECT_EQ( string( "SELECT * FROM table AS an_alias;" ), stmt.get_sql() );
}

TEST( SQLiteSimpleSelectTest, OneColumnTest )
{
	SimpleSelectStatement stmt( "table" );

	stmt.addColumn("name");

	EXPECT_EQ( string( "SELECT name FROM table;" ), stmt.get_sql() );
}

TEST( SQLiteSimpleSelectTest, MultipleColumnTest )
{
	SimpleSelectStatement stmt( "table" );

	stmt.addColumn("last_name");
	stmt.addColumn("first_name");
	stmt.addColumn("age");

	EXPECT_EQ( string( "SELECT last_name, first_name, age FROM table;" ), stmt.get_sql() );
}

TEST( SQLiteSimpleSelectTest, FilterTest )
{
	SimpleSelectStatement stmt( "table" );

	Expression expr = Expression( Expression("lastname") == "\"jones\"") && Expression( Expression("age") <= 40 );

	stmt.addWhere( expr );

	EXPECT_EQ( string( "SELECT * FROM table WHERE ((lastname) == (\"jones\")) and ((age) <= (40));" ), stmt.get_sql() );
}


TEST( SQLiteSimpleSelectTest, GroupByTest )
{
	SimpleSelectStatement stmt( "table" );

	stmt.addGroup( "lastname" );
	stmt.addGroup( "age" );

	stmt.addHaving( Expression( "lastname" ) == "\"Jones\"" );

	EXPECT_EQ( string( "SELECT * FROM table GROUP BY lastname, age HAVING (lastname) == (\"Jones\");" ), stmt.get_sql() );
}


TEST( SQLiteSimpleSelectTest, SingleOrderingTermTest )
{
	SimpleSelectStatement stmt( "table" );

	stmt.addOrderingTerm( "lastname" );

	EXPECT_EQ( string( "SELECT * FROM table ORDER BY lastname;" ), stmt.get_sql() );
}

TEST( SQLiteSimpleSelectTest, MultipleOrderingTermTest )
{
	SimpleSelectStatement stmt( "table" );

	stmt.addColumn("last_name");
	stmt.addColumn("first_name");
	stmt.addColumn("age");

	stmt.addOrderingTerm( "lastname" );
	stmt.addOrderingTerm( "age" );

	EXPECT_EQ( string( "SELECT last_name, first_name, age FROM table ORDER BY lastname, age;" ), stmt.get_sql() );
}

TEST( SQLiteSimpleSelectTest, AddLimitTest )
{
	SimpleSelectStatement stmt( "table" );

	stmt.addLimit( 30 );

	EXPECT_EQ( string( "SELECT * FROM table LIMIT 30;" ), stmt.get_sql() );
}

TEST( SQLiteSimpleSelectTest, AddLimitAndOffsetTest )
{
	SimpleSelectStatement stmt( "table" );

	stmt.addLimit( 30, 50 );

	EXPECT_EQ( string( "SELECT * FROM table LIMIT 30 OFFSET 50;" ), stmt.get_sql() );
}

TEST( SQLiteSimpleSelectTest, TemporyTest )
{
	EXPECT_EQ( string( "SELECT * FROM table ORDER BY lastname, age LIMIT 30 OFFSET 50;" ),
						SimpleSelectStatement( "table" )
							.addLimit( 30, 50)
							.addOrderingTerm( "lastname" )
							.addOrderingTerm( "age" )
							.get_sql() );
}

/**
 * Test class UpdateStatement
 */

TEST( UpdateStatements, without_a_table_name_will_throw )
{
    EXPECT_THROW( UpdateStatement(""), StatementError );
}

TEST( UpdateStatements, without_assignments_will_throw )
{
	EXPECT_THROW( UpdateStatement( "persons" ).get_sql(), StatementError );
}

TEST( UpdateStatements, can_be_build_from_string_assignments )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", "'Joe'" );
	stmt.addAssignment( "lastname", "'Blog'" );

	EXPECT_EQ( string( "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_sql() );
}

TEST( UpdateStatements, cna_be_build_from_expression_assignements )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	EXPECT_EQ( string( "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';"), stmt.get_sql() );
}

TEST( UpdateStatements, can_prepend_a_db_name_to_a_table )
{
    UpdateStatement stmt( "persons", "thedb" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	EXPECT_EQ( string( "UPDATE thedb.persons SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_sql() );
}

TEST( UpdateStatements, can_add_an_index_by_clause )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	stmt.indexBy( "firstname_idx" );

	EXPECT_EQ( string( "UPDATE persons INDEXED BY firstname_idx SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_sql() );
}

TEST( UpdateStatements, can_change_an_index_by_clause )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	stmt.indexBy( "firstname_idx" );
	stmt.indexBy( "lastname_idx" );

	EXPECT_EQ( string( "UPDATE persons INDEXED BY lastname_idx SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_sql() );
}

TEST( UpdateStatements, can_have_the_index_by_clause_reset )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	stmt.indexBy( "firstname_idx" );

	stmt.indexBy( "" );

	EXPECT_EQ( string( "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_sql() );
}

TEST( UpdateStatements, can_add_a_where_clause )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	Expression where_clause(Expression("firstname") == Expression("Jane"));

	stmt.setCondition( where_clause );

	EXPECT_EQ( string( "UPDATE persons SET firstname = 'Joe', lastname = 'Blog' WHERE (firstname) == (Jane);" ), stmt.get_sql() );
}

TEST( UpdateStatements, can_have_the_where_clause_reset )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	Expression where_clause(Expression("firstname") == Expression("Jane"));

	stmt.setCondition( where_clause );

	stmt.setCondition( EXPR_TRUE );

	EXPECT_EQ( string( "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_sql() );
}

TEST( UpdateStatements, can_add_a_conflict_clause )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	stmt.setConflictResolution( eConflictResolution::ROLLBACK );

	EXPECT_EQ( string( "UPDATE OR ROLLBACK persons SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_sql() );
}

TEST( UpdateStatements, can_be_constructed_using_builder_pattern )
{
	EXPECT_EQ(
		string( "UPDATE OR IGNORE persons INDEXED BY index_1 SET firstname = 'Joe', lastname = 'Blog' WHERE lastname == 'noone';" ),
		UpdateStatement( "persons" )
			.addAssignment( "firstname", Expression("'Joe'") )
			.addAssignment( "lastname", "'Blog'" )
			.setConflictResolution( eConflictResolution::IGNORE )
			.indexBy( "index_1" )
			.setCondition( Expression("lastname == 'noone'") )
			.get_sql()
	);
}



TEST( DeleteStatements, without_a_table_name_will_throw )
{
    EXPECT_THROW( DeleteStatement(""), StatementError );
}

TEST( DeleteStatements, with_a_table_name_generate_a_statement )
{
	EXPECT_EQ( string( "DELETE FROM person;" ), DeleteStatement("person").get_sql() );
}

TEST( DeleteStatements, can_prepend_a_db_name_to_a_table )
{
	EXPECT_EQ( string( "DELETE FROM thedb.person;" ), DeleteStatement("person", "thedb").get_sql() );
}

TEST( DeleteStatements, can_generate_an_index_by_clause )
{
	DeleteStatement stmt("person");

	stmt.indexBy( "firstname_idx" );

	EXPECT_EQ( string("DELETE FROM person INDEXED BY firstname_idx;"), stmt.get_sql());
}

TEST( DeleteStatements, can_have_the_index_by_clause_changed )
{
	DeleteStatement stmt("person");

	stmt.indexBy( "firstname_idx" );
	stmt.indexBy( "lastname_idx" );

	EXPECT_EQ( string("DELETE FROM person INDEXED BY lastname_idx;"), stmt.get_sql());
}

TEST( DeleteStatements, can_have_the_index_by_clause_removed )
{
	DeleteStatement stmt("person");

	stmt.indexBy( "firstname_idx" );
	stmt.indexBy( "" );

	EXPECT_EQ( string("DELETE FROM person;"), stmt.get_sql() );
}

TEST( DeleteStatements, can_have_a_where_clause )
{
	DeleteStatement stmt("person");

	stmt.setCondition( Expression( "lastname" ) == Expression( "Doe" ) );

	EXPECT_EQ( string("DELETE FROM person WHERE (lastname) == (Doe);"),  stmt.get_sql() );
}

TEST( DeleteStatements, will_discard_redundant_expressions )
{
	DeleteStatement stmt("person");

	stmt.setCondition( Expression( "lastname" ) == Expression( "Doe" ) );
	stmt.setCondition( Expression( EXPR_TRUE ) );

	EXPECT_EQ( string("DELETE FROM person;"), stmt.get_sql() );
}

TEST( DeleteStatements, can_be_constructed_piece_by_piece )
{
	DeleteStatement stmt("person", "thedb");

	stmt.indexBy( "firstname_idx" );
	stmt.setCondition( Expression( "lastname" ) == Expression( "Doe" ) );

	EXPECT_EQ( string("DELETE FROM thedb.person INDEXED BY firstname_idx WHERE (lastname) == (Doe);"), stmt.get_sql() );
}

TEST( DeleteStatements, can_be_constructed_using_builder_pattern )
{
	EXPECT_EQ(
		string( "DELETE FROM thedb.person INDEXED BY firstname_idx WHERE (lastname) == (Doe);" ),
		DeleteStatement("person", "thedb")
			.indexBy( "firstname_idx" )
			.setCondition( Expression( "lastname" ) == Expression( "Doe" ) )
			.get_sql()
	);
}
