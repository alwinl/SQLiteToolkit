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

TEST( SQLiteCreateTest, NoTableNameTest )
{
    try {
        InsertStatement("");
		FAIL() << "Exception should have occurred";
    }
    catch( StatementError& e ) {
        EXPECT_EQ( string( "*** Error occurred: insert statement invalid without table name"), e.details() );
    }
}

TEST( SQLiteCreateTest, SimpleTableName )
{
	InsertStatement stmt( "persons" );

	EXPECT_EQ( stmt.get_statement(), string("INSERT INTO persons DEFAULT VALUES;") );
}

TEST( SQLiteCreateTest, TableAndDBName )
{
	InsertStatement stmt( "persons", "TheDB" );

	EXPECT_EQ( stmt.get_statement(), string("INSERT INTO TheDB.persons DEFAULT VALUES;") );
}

TEST( SQLiteCreateTest, SimpleAssignments )
{
	InsertStatement stmt( "persons" );

	stmt.addAssignment( "firstname", "'Joe'" );
	stmt.addAssignment( "lastname", "'Blog'" );

	EXPECT_EQ( stmt.get_statement(), string("INSERT INTO persons ( firstname, lastname ) VALUES ( 'Joe', 'Blog' );") );
}

TEST( SQLiteCreateTest, SelectAssignment )
{
	InsertStatement stmt( "persons" );

	SelectStatement selector( SelectCore( SingleSource( "other" ) ) );

	stmt.setSelectStatement( selector );

	EXPECT_EQ( stmt.get_statement(), string("INSERT INTO persons SELECT * FROM other;") );
}

TEST( SQLiteCreateTest, ConflictTest )
{
	InsertStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	stmt.setConflictResolution( InsertStatement::REPLACE );

	EXPECT_EQ( stmt.get_statement(), string("INSERT OR REPLACE INTO persons ( firstname, lastname ) VALUES ( 'Joe', 'Blog' );") );
}

TEST( SQLiteCreateTest, TemporyTest1 )
{
	EXPECT_EQ( InsertStatement( "persons" )
					.addAssignment( "firstname", Expression("'Joe'") )
					.addAssignment( "lastname", "'Blog'" )
					.setConflictResolution( InsertStatement::FAIL )
					.get_statement(),
				string("INSERT OR FAIL INTO persons ( firstname, lastname ) VALUES ( 'Joe', 'Blog' );") );
}

TEST( SQLiteCreateTest, TemporyTest2 )
{
	EXPECT_EQ( InsertStatement( "persons" )
					.setSelectStatement( SelectStatement( SelectCore( SingleSource( "other" ) ) ) )
					.setConflictResolution( InsertStatement::FAIL )
					.get_statement(),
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

	EXPECT_EQ( string( "SELECT * FROM people"), string(source) );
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

TEST( SQLiteSingleSourceTest, Tempory2 )
{
	SelectStatement stmt( SelectCore(SingleSource( "people" )) );

	EXPECT_EQ(
		string( "SELECT * FROM people AS employee" ),
		string( SingleSource( stmt )
			.setAlias( "employee" )
			.indexBy( "idx" ) )
	);
}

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
TEST( SQLiteRetrieveTest, NoTableNameTest )
{
    try {
        SelectStatement( SelectCore(SingleSource( "" )) );
		FAIL() << "Exception should have occurred";
    }
    catch( StatementError& e ) {
        EXPECT_EQ( string( "*** Error occurred: SingleSource invalid without a source name"), e.details() );
    }
}

TEST( SQLiteRetrieveTest, SimpleConstructionTest )
{
	SelectStatement stmt( SelectCore(SingleSource( "table" )) );

	EXPECT_EQ( string( "SELECT * FROM table;" ), stmt.get_statement() );
}

TEST( SQLiteRetrieveTest, ExtraSelectCoreTest )
{
	SelectStatement stmt( SelectCore(SingleSource( "table" )) );

	stmt.add( SelectCore( SingleSource( "person" ) ), SelectStatement::UNION );

	EXPECT_EQ( string( "SELECT * FROM table UNION SELECT * FROM person;" ), stmt.get_statement() );
}

TEST( SQLiteRetrieveTest, MultipleSelectCoresTest )
{
	SelectStatement stmt( SelectCore(SingleSource( "table" )) );

	stmt.add( SelectCore( SingleSource( "person" ) ), SelectStatement::UNION );
	stmt.add( SelectCore( SingleSource( "person2" ) ), SelectStatement::UNIONALL );
	stmt.add( SelectCore( SingleSource( "person3" ) ), SelectStatement::INTERSECT );
	stmt.add( SelectCore( SingleSource( "person4" ) ), SelectStatement::EXCEPT );

	EXPECT_EQ( string( "SELECT * FROM table UNION SELECT * FROM person UNION ALL SELECT * FROM person2 INTERSECT SELECT * FROM person3 EXCEPT SELECT * FROM person4;" ), stmt.get_statement() );
}

TEST( SQLiteRetrieveTest, SingleOrderingTermTest )
{
	SelectStatement stmt( SelectCore( SingleSource("table") ) );

	stmt.addOrderingTerm( "lastname" );

	EXPECT_EQ( string( "SELECT * FROM table ORDER BY lastname;" ), stmt.get_statement() );
}

TEST( SQLiteRetrieveTest, MultipleOrderingTermTest )
{
	SelectStatement stmt( SelectCore( SingleSource("table") ) );

	stmt.addOrderingTerm( "lastname" );
	stmt.addOrderingTerm( "age" );

	EXPECT_EQ( string( "SELECT * FROM table ORDER BY lastname, age;" ), stmt.get_statement() );
}

TEST( SQLiteRetrieveTest, AddLimitTest )
{
	SelectStatement stmt( SelectCore(SingleSource("table")) );

	stmt.add( 30 );

	EXPECT_EQ( string( "SELECT * FROM table LIMIT 30;" ), stmt.get_statement() );
}

TEST( SQLiteRetrieveTest, AddLimitAndOffsetTest )
{
	SelectStatement stmt( SelectCore(SingleSource("table")) );

	stmt.add( 30, 50 );

	EXPECT_EQ( string( "SELECT * FROM table LIMIT 30 OFFSET 50;" ), stmt.get_statement() );
}

TEST( SQLiteRetrieveTest, TemporyTest )
{
	EXPECT_EQ( string( "SELECT * FROM table UNION SELECT * FROM person ORDER BY lastname, age LIMIT 30 OFFSET 50;" ),
						SelectStatement( SelectCore(SingleSource("table")) )
							.add( SelectCore( SingleSource("person") ), SelectStatement::UNION )
							.add( 30, 50)
							.addOrderingTerm( "lastname" )
							.addOrderingTerm( "age" )
							.get_statement() );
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

	EXPECT_EQ( string( "SELECT * FROM table;" ), stmt.get_statement() );
}

TEST( SQLiteSimpleSelectTest, TableAliasTest )
{
	SimpleSelectStatement stmt( "table", "", "an_alias" );

	EXPECT_EQ( string( "SELECT * FROM table AS an_alias;" ), stmt.get_statement() );
}

TEST( SQLiteSimpleSelectTest, OneColumnTest )
{
	SimpleSelectStatement stmt( "table" );

	stmt.addColumn("name");

	EXPECT_EQ( string( "SELECT name FROM table;" ), stmt.get_statement() );
}

TEST( SQLiteSimpleSelectTest, MultipleColumnTest )
{
	SimpleSelectStatement stmt( "table" );

	stmt.addColumn("last_name");
	stmt.addColumn("first_name");
	stmt.addColumn("age");

	EXPECT_EQ( string( "SELECT last_name, first_name, age FROM table;" ), stmt.get_statement() );
}

TEST( SQLiteSimpleSelectTest, FilterTest )
{
	SimpleSelectStatement stmt( "table" );

	Expression expr = Expression( Expression("lastname") == "\"jones\"") && Expression( Expression("age") <= 40 );

	stmt.addWhere( expr );

	EXPECT_EQ( string( "SELECT * FROM table WHERE ((lastname) == (\"jones\")) and ((age) <= (40));" ), stmt.get_statement() );
}


TEST( SQLiteSimpleSelectTest, GroupByTest )
{
	SimpleSelectStatement stmt( "table" );

	stmt.addGroup( "lastname" );
	stmt.addGroup( "age" );

	stmt.addHaving( Expression( "lastname" ) == "\"Jones\"" );

	EXPECT_EQ( string( "SELECT * FROM table GROUP BY lastname, age HAVING (lastname) == (\"Jones\");" ), stmt.get_statement() );
}


TEST( SQLiteSimpleSelectTest, SingleOrderingTermTest )
{
	SimpleSelectStatement stmt( "table" );

	stmt.addOrderingTerm( "lastname" );

	EXPECT_EQ( string( "SELECT * FROM table ORDER BY lastname;" ), stmt.get_statement() );
}

TEST( SQLiteSimpleSelectTest, MultipleOrderingTermTest )
{
	SimpleSelectStatement stmt( "table" );

	stmt.addColumn("last_name");
	stmt.addColumn("first_name");
	stmt.addColumn("age");

	stmt.addOrderingTerm( "lastname" );
	stmt.addOrderingTerm( "age" );

	EXPECT_EQ( string( "SELECT last_name, first_name, age FROM table ORDER BY lastname, age;" ), stmt.get_statement() );
}

TEST( SQLiteSimpleSelectTest, AddLimitTest )
{
	SimpleSelectStatement stmt( "table" );

	stmt.addLimit( 30 );

	EXPECT_EQ( string( "SELECT * FROM table LIMIT 30;" ), stmt.get_statement() );
}

TEST( SQLiteSimpleSelectTest, AddLimitAndOffsetTest )
{
	SimpleSelectStatement stmt( "table" );

	stmt.addLimit( 30, 50 );

	EXPECT_EQ( string( "SELECT * FROM table LIMIT 30 OFFSET 50;" ), stmt.get_statement() );
}

TEST( SQLiteSimpleSelectTest, TemporyTest )
{
	EXPECT_EQ( string( "SELECT * FROM table ORDER BY lastname, age LIMIT 30 OFFSET 50;" ),
						SimpleSelectStatement( "table" )
							.addLimit( 30, 50)
							.addOrderingTerm( "lastname" )
							.addOrderingTerm( "age" )
							.get_statement() );
}

/**
 * Test class UpdateStatement
 */

TEST( SQLiteUpdateTest, NoTableNameTest )
{
    try {
        UpdateStatement("");
		FAIL() << "Exception should have occurred";
    }
    catch( StatementError& e ) {
        EXPECT_EQ( string( "*** Error occurred: update statement invalid without table name"), e.details() );
    }
}

TEST( SQLiteUpdateTest, NoAssignmentsTest )
{
	UpdateStatement stmt( "persons" );

	EXPECT_EQ( string( "/* cannot create update statement */;"),  stmt.get_statement() );
}

TEST( SQLiteUpdateTest, TableNameAndSimpleAssignmentsTest )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	EXPECT_EQ( string( "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';"), stmt.get_statement() );
}

TEST( SQLiteUpdateTest, TableNameAndStringAssignmentsTest )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", "'Joe'" );
	stmt.addAssignment( "lastname", "'Blog'" );

	EXPECT_EQ( string( "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_statement() );
}

TEST( SQLiteUpdateTest, TableNameWithDBNameTest )
{
    UpdateStatement stmt( "persons", "thedb" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	EXPECT_EQ( string( "UPDATE thedb.persons SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_statement() );
}

TEST( SQLiteUpdateTest, IndexTest )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	stmt.indexBy( "firstname_idx" );

	EXPECT_EQ( string( "UPDATE persons INDEXED BY firstname_idx SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_statement() );
}

TEST( SQLiteUpdateTest, ChangeIndexTest )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	stmt.indexBy( "lastname_idx" );

	EXPECT_EQ( string( "UPDATE persons INDEXED BY lastname_idx SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_statement() );
}

TEST( SQLiteUpdateTest, ResetIndexTest )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	stmt.indexBy( "firstname_idx" );

	stmt.indexBy( "" );

	EXPECT_EQ( string( "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_statement() );
}

TEST( SQLiteUpdateTest, ConditionTest )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	Expression where_clause(Expression("firstname") == Expression("Jane"));

	stmt.setCondition( where_clause );

	EXPECT_EQ( string( "UPDATE persons SET firstname = 'Joe', lastname = 'Blog' WHERE (firstname) == (Jane);" ), stmt.get_statement() );
}

TEST( SQLiteUpdateTest, ResetConditionTest )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	Expression where_clause(Expression("firstname") == Expression("Jane"));

	stmt.setCondition( where_clause );

	stmt.setCondition( EXPR_TRUE );

	EXPECT_EQ( string( "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_statement() );
}

TEST( SQLiteUpdateTest, ConflictTest )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	stmt.setConflictResolution( UpdateStatement::ROLLBACK );

	EXPECT_EQ( string( "UPDATE OR ROLLBACK persons SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_statement() );
}

TEST( SQLiteUpdateTest, TemporyTest )
{
	EXPECT_EQ(
		string( "UPDATE OR IGNORE persons INDEXED BY index_1 SET firstname = 'Joe', lastname = 'Blog' WHERE lastname == 'noone';" ),
		UpdateStatement( "persons" )
			.addAssignment( "firstname", Expression("'Joe'") )
			.addAssignment( "lastname", "'Blog'" )
			.setConflictResolution( UpdateStatement::IGNORE )
			.indexBy( "index_1" )
			.setCondition( Expression("lastname == 'noone'") )
			.get_statement()
	);
}



TEST( SQLiteDeleteTest, NoTableNameTest )
{
    try {
        DeleteStatement("");
		FAIL() << "Exception should have occurred";
    }
    catch( StatementError& e ) {
        EXPECT_EQ( string( "*** Error occurred: delete statement invalid without table name"), e.details() );
    }
}

TEST( SQLiteDeleteTest, SimpleTest )
{
	DeleteStatement stmt("person");

	EXPECT_EQ( string( "DELETE FROM person;" ), stmt.get_statement() );
}

TEST( SQLiteDeleteTest, SimpleWithDBNameTest )
{
	DeleteStatement stmt("person", "thedb");

	EXPECT_EQ( string( "DELETE FROM thedb.person;" ), stmt.get_statement() );
}

TEST( SQLiteDeleteTest, IndexTest )
{
	DeleteStatement stmt("person");

	stmt.indexBy( "firstname_idx" );

	EXPECT_EQ( string("DELETE FROM person INDEXED BY firstname_idx;"), stmt.get_statement());
}

TEST( SQLiteDeleteTest, ChangeIndexTest )
{
	DeleteStatement stmt("person");

	stmt.indexBy( "firstname_idx" );
	stmt.indexBy( "lastname_idx" );

	EXPECT_EQ( string("DELETE FROM person INDEXED BY lastname_idx;"), stmt.get_statement());
}

TEST( SQLiteDeleteTest, ResetIndexTest )
{
	DeleteStatement stmt("person");

	stmt.indexBy( "firstname_idx" );
	stmt.indexBy( "" );

	EXPECT_EQ( string("DELETE FROM person;"), stmt.get_statement() );
}

TEST( SQLiteDeleteTest, ConditionTest )
{
	DeleteStatement stmt("person");

	stmt.setCondition( Expression( "lastname" ) == Expression( "Doe" ) );

	EXPECT_EQ( string("DELETE FROM person WHERE (lastname) == (Doe);"),  stmt.get_statement() );
}

TEST( SQLiteDeleteTest, ResetConditionTest )
{
	DeleteStatement stmt("person");

	stmt.setCondition( Expression( "lastname" ) == Expression( "Doe" ) );
	stmt.setCondition( Expression( EXPR_TRUE ) );

	EXPECT_EQ( string("DELETE FROM person;"), stmt.get_statement() );
}

TEST( SQLiteDeleteTest, EverythingTest )
{
	DeleteStatement stmt("person", "thedb");

	stmt.indexBy( "firstname_idx" );
	stmt.setCondition( Expression( "lastname" ) == Expression( "Doe" ) );

	EXPECT_EQ( string("DELETE FROM thedb.person INDEXED BY firstname_idx WHERE (lastname) == (Doe);"), stmt.get_statement() );
}

TEST( SQLiteDeleteTest, TemporyTest )
{
	EXPECT_EQ(
		string( "DELETE FROM thedb.person INDEXED BY firstname_idx WHERE (lastname) == (Doe);" ),
		DeleteStatement("person", "thedb")
			.indexBy( "firstname_idx" )
			.setCondition( Expression( "lastname" ) == Expression( "Doe" ) )
			.get_statement()
	);
}
