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
    @file test_sqlitemanipulation.cpp Test the standard CRUD classes

	Classes tested:
		InsertStatement
		SelectStatement
		SimpleSelectStatement
		UpdateStatement
		DeleteStatement
 **/

#include "test_sqlitemanipulation.h"

CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteCreateTest );
CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteSingleSourceTest );
CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteSingleJoinSourceTest );
CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteSelectCoreTest );
CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteRetrieveTest );
CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteSimpleSelectTest );
CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteUpdateTest );
CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteDeleteTest );

#include "../src/SQLStatementBuilder.h"

#include <cstdio>

using namespace std;

void SQLiteCreateTest::NoTableNameTest()
{
    try {
        InsertStatement("");
		CPPUNIT_FAIL( "Exception should have occurred" );
    }
    catch( StatementError& e ) {
        CPPUNIT_ASSERT_EQUAL( string( "*** Error occurred: insert statement invalid without table name"), e.details() );
    }
}

void SQLiteCreateTest::SimpleTableName()
{
	InsertStatement stmt( "persons" );

	CPPUNIT_ASSERT_EQUAL( stmt.get_statement(), string("INSERT INTO persons DEFAULT VALUES;") );
}

void SQLiteCreateTest::TableAndDBName()
{
	InsertStatement stmt( "persons", "TheDB" );

	CPPUNIT_ASSERT_EQUAL( stmt.get_statement(), string("INSERT INTO TheDB.persons DEFAULT VALUES;") );
}

void SQLiteCreateTest::SimpleAssignments()
{
	InsertStatement stmt( "persons" );

	stmt.addAssignment( "firstname", "'Joe'" );
	stmt.addAssignment( "lastname", "'Blog'" );

	CPPUNIT_ASSERT_EQUAL( stmt.get_statement(), string("INSERT INTO persons ( firstname, lastname ) VALUES ( 'Joe', 'Blog' );") );
}

void SQLiteCreateTest::SelectAssignment()
{
	InsertStatement stmt( "persons" );

	SelectStatement selector( SelectCore( SingleSource( "other" ) ) );

	stmt.setSelectStatement( selector );

	CPPUNIT_ASSERT_EQUAL( stmt.get_statement(), string("INSERT INTO persons SELECT * FROM other;") );
}

void SQLiteCreateTest::ConflictTest()
{
	InsertStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	stmt.setConflictResolution( InsertStatement::REPLACE );

	CPPUNIT_ASSERT_EQUAL( stmt.get_statement(), string("INSERT OR REPLACE INTO persons ( firstname, lastname ) VALUES ( 'Joe', 'Blog' );") );
}

void SQLiteCreateTest::TemporyTest1()
{
	CPPUNIT_ASSERT_EQUAL( InsertStatement( "persons" )
					.addAssignment( "firstname", Expression("'Joe'") )
					.addAssignment( "lastname", "'Blog'" )
					.setConflictResolution( InsertStatement::FAIL )
					.get_statement(),
				string("INSERT OR FAIL INTO persons ( firstname, lastname ) VALUES ( 'Joe', 'Blog' );") );
}

void SQLiteCreateTest::TemporyTest2()
{
	CPPUNIT_ASSERT_EQUAL( InsertStatement( "persons" )
					.setSelectStatement( SelectStatement( SelectCore( SingleSource( "other" ) ) ) )
					.setConflictResolution( InsertStatement::FAIL )
					.get_statement(),
				string("INSERT OR FAIL INTO persons SELECT * FROM other;") );
}


/**
 * Test class SingleSource
 */
void SQLiteSingleSourceTest::NoTableNameTest()
{
    try {
        SingleSource("");
		CPPUNIT_FAIL( "Exception should have occurred" );
    }
    catch( StatementError& e ) {
        CPPUNIT_ASSERT_EQUAL( string( "*** Error occurred: SingleSource invalid without a source name"), e.details() );
    }
}

void SQLiteSingleSourceTest::SimpleTableNameTest()
{
	SingleSource source( "persons" );

	CPPUNIT_ASSERT_EQUAL( string( "persons"), string(source) );
}

void SQLiteSingleSourceTest::TableNameWithDBTest()
{
	SingleSource source( "persons", "thedb" );

	CPPUNIT_ASSERT_EQUAL( string( "thedb.persons"), string(source) );
}

void SQLiteSingleSourceTest::SelectStmtTest()
{
	SelectStatement stmt( SelectCore( SingleSource( "people" ) ) );

	SingleSource source( stmt);

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM people"), string(source) );
}

void SQLiteSingleSourceTest::AliasTest()
{
	SingleSource source( "persons" );

	source.setAlias( "employee" );

	CPPUNIT_ASSERT_EQUAL( string( "persons AS employee"), string(source) );
}

void SQLiteSingleSourceTest::IndexTest()
{
	SingleSource source( "persons" );

	source.indexBy( "idx" );

	CPPUNIT_ASSERT_EQUAL( string( "persons INDEXED BY idx"), string(source) );
}

void SQLiteSingleSourceTest::ClearAliasTest()
{
	SingleSource source( "persons" );

	source.setAlias( "employee" );
	source.setAlias( "" );

	CPPUNIT_ASSERT_EQUAL( string( "persons"), string(source) );
}

void SQLiteSingleSourceTest::ClearIndexTest()
{
	SingleSource source( "persons" );

	source.indexBy( "idx" );
	source.indexBy( "" );

	CPPUNIT_ASSERT_EQUAL( string( "persons"), string(source) );
}

void SQLiteSingleSourceTest::Tempory1()
{
	CPPUNIT_ASSERT_EQUAL(
		string( "thedb.persons AS employee INDEXED BY idx" ),
		string( SingleSource( "persons", "thedb" )
			.setAlias( "employee" )
			.indexBy( "idx" ) )

	);
}

void SQLiteSingleSourceTest::Tempory2()
{
	SelectStatement stmt( SelectCore(SingleSource( "people" )) );

	CPPUNIT_ASSERT_EQUAL(
		string( "SELECT * FROM people AS employee" ),
		string( SingleSource( stmt )
			.setAlias( "employee" )
			.indexBy( "idx" ) )
	);
}

/**
 * Test class SingleJoinSource
 */
void SQLiteSingleJoinSourceTest::ConstructionTest()
{
	SingleSource aSource( "table" );

	SingleJoinSource stmt( aSource );

	CPPUNIT_ASSERT_EQUAL( string( ", table"),  string( stmt ) );
}

void SQLiteSingleJoinSourceTest::InnerJoinTest()
{
	SingleSource aSource( "table" );
	CPPUNIT_ASSERT_EQUAL( string( " INNER JOIN table"),  string( SingleJoinSource(aSource, SingleJoinSource::INNER_JOIN) ) );
}

void SQLiteSingleJoinSourceTest::LeftJoinTest()
{
	SingleSource aSource( "table" );
	CPPUNIT_ASSERT_EQUAL( string( " LEFT JOIN table"),  string( SingleJoinSource(aSource, SingleJoinSource::LEFT_JOIN) ) );
}

void SQLiteSingleJoinSourceTest::OuterJoinTest()
{
	SingleSource aSource( "table" );
	CPPUNIT_ASSERT_EQUAL( string( " OUTER JOIN table"),  string( SingleJoinSource(aSource, SingleJoinSource::OUTER_JOIN) ) );
}

void SQLiteSingleJoinSourceTest::LeftOuterJoinTest()
{
	SingleSource aSource( "table" );
	CPPUNIT_ASSERT_EQUAL( string( " LEFT OUTER JOIN table"),  string( SingleJoinSource(aSource, SingleJoinSource::LEFT_OUTER_JOIN) ) );
}

void SQLiteSingleJoinSourceTest::ExpressionConstraint()
{
	SingleSource aSource( "table" );

	SingleJoinSource stmt( aSource );

	stmt.AddConstraint( Expression( Expression("lastname") == Expression("'Jones'")) );

	CPPUNIT_ASSERT_EQUAL( string( ", table ON (lastname) == ('Jones')"),  string(stmt) );
}

void SQLiteSingleJoinSourceTest::ColumnConstraint()
{
	SingleSource aSource( "table" );

	SingleJoinSource stmt( aSource );

	vector<string> columns;

	columns.push_back( "lastname" );
	columns.push_back( "firstname" );

	stmt.AddConstraint( columns );

	CPPUNIT_ASSERT_EQUAL( string( ", table USING ( lastname, firstname )"),  string(stmt) );
}

/**
 * Test class SelectCore
 */
void SQLiteSelectCoreTest::InvalidConstructionTest()
{
    try {
        SelectCore(SingleSource( "" ));
		CPPUNIT_FAIL( "Exception should have occurred" );
    }
    catch( StatementError& e ) {
        CPPUNIT_ASSERT_EQUAL( string( "*** Error occurred: SingleSource invalid without a source name"), e.details() );
    }
}

void SQLiteSelectCoreTest::SimpleConstructionTest()
{
	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table" ), string( SelectCore( SingleSource( "table" ) ) ) );
}

void SQLiteSelectCoreTest::AddResultColumn()
{
	SelectCore stmt( SingleSource( "table" ) );

	stmt.addColumn( string("firstname") );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT firstname FROM table" ), string( stmt ) );
}

void SQLiteSelectCoreTest::AddResultColumns()
{
	SelectCore stmt( SingleSource( "table" ) );

	stmt.addColumn( string("firstname") );
	stmt.addColumn( string("lastname") );
	stmt.addColumn( string("age") );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT firstname, lastname, age FROM table" ), string( stmt ) );
}

void SQLiteSelectCoreTest::AddJoinSource()
{
	SelectCore stmt( SingleSource( "table" ) );

	SingleSource newSource( "persons" );
	stmt.add( SingleJoinSource( newSource ) );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table, persons" ), string( stmt ) );
}

void SQLiteSelectCoreTest::AddJoinSources()
{
	SelectCore stmt( SingleSource( "table" ) );

	SingleSource newSource( "persons" );
	stmt.add( SingleJoinSource( newSource, SingleJoinSource::LEFT_JOIN ) );

	SingleSource newSource2( "employees" );
	stmt.add( SingleJoinSource( newSource2, SingleJoinSource::INNER_JOIN ) );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table LEFT JOIN persons INNER JOIN employees" ), string( stmt ) );
}

void SQLiteSelectCoreTest::AddOrderingTerm()
{
	SelectCore stmt( SingleSource( "table" ) );

	stmt.addOrderingTerm( "OrderTerm" );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table GROUP BY OrderTerm" ), string( stmt ) );
}

void SQLiteSelectCoreTest::AddOrderingTerms()
{
	SelectCore stmt( SingleSource( "table" ) );

	stmt.addOrderingTerm( "OrderTerm" );
	stmt.addOrderingTerm( "Another" );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table GROUP BY OrderTerm, Another" ), string( stmt ) );
}

void SQLiteSelectCoreTest::AddWhereClause()
{
	SelectCore stmt( SingleSource( "table" ) );

	stmt.addWhere( Expression("lastname") == Expression("'Jones'") );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table WHERE (lastname) == ('Jones')" ), string( stmt ) );
}

void SQLiteSelectCoreTest::AddHavingWithOrderingTermClause()
{
	SelectCore stmt( SingleSource( "table" ) );

	stmt.addOrderingTerm( "OrderTerm" );
	stmt.addHaving( Expression("lastname") == Expression("'Jones'") );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table GROUP BY OrderTerm HAVING (lastname) == ('Jones')" ), string( stmt ) );
}

void SQLiteSelectCoreTest::AddHavingWithoutOrderingTermClause()
{
	SelectCore stmt( SingleSource( "table" ) );

	stmt.addHaving( Expression("lastname") == Expression("'Jones'") );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table" ), string( stmt ) );
}


/**
 * Test class SelectStatement
 */
void SQLiteRetrieveTest::NoTableNameTest()
{
    try {
        SelectStatement( SelectCore(SingleSource( "" )) );
		CPPUNIT_FAIL( "Exception should have occurred" );
    }
    catch( StatementError& e ) {
        CPPUNIT_ASSERT_EQUAL( string( "*** Error occurred: SingleSource invalid without a source name"), e.details() );
    }
}

void SQLiteRetrieveTest::SimpleConstructionTest()
{
	SelectStatement stmt( SelectCore(SingleSource( "table" )) );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table;" ), stmt.get_statement() );
}

void SQLiteRetrieveTest::ExtraSelectCoreTest()
{
	SelectStatement stmt( SelectCore(SingleSource( "table" )) );

	stmt.add( SelectCore( SingleSource( "person" ) ), SelectStatement::UNION );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table UNION SELECT * FROM person;" ), stmt.get_statement() );
}

void SQLiteRetrieveTest::MultipleSelectCoresTest()
{
	SelectStatement stmt( SelectCore(SingleSource( "table" )) );

	stmt.add( SelectCore( SingleSource( "person" ) ), SelectStatement::UNION );
	stmt.add( SelectCore( SingleSource( "person2" ) ), SelectStatement::UNIONALL );
	stmt.add( SelectCore( SingleSource( "person3" ) ), SelectStatement::INTERSECT );
	stmt.add( SelectCore( SingleSource( "person4" ) ), SelectStatement::EXCEPT );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table UNION SELECT * FROM person UNION ALL SELECT * FROM person2 INTERSECT SELECT * FROM person3 EXCEPT SELECT * FROM person4;" ), stmt.get_statement() );
}

void SQLiteRetrieveTest::SingleOrderingTermTest()
{
	SelectStatement stmt( SelectCore( SingleSource("table") ) );

	stmt.addOrderingTerm( "lastname" );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table ORDER BY lastname;" ), stmt.get_statement() );
}

void SQLiteRetrieveTest::MultipleOrderingTermTest()
{
	SelectStatement stmt( SelectCore( SingleSource("table") ) );

	stmt.addOrderingTerm( "lastname" );
	stmt.addOrderingTerm( "age" );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table ORDER BY lastname, age;" ), stmt.get_statement() );
}

void SQLiteRetrieveTest::AddLimitTest()
{
	SelectStatement stmt( SelectCore(SingleSource("table")) );

	stmt.add( 30 );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table LIMIT 30;" ), stmt.get_statement() );
}

void SQLiteRetrieveTest::AddLimitAndOffsetTest()
{
	SelectStatement stmt( SelectCore(SingleSource("table")) );

	stmt.add( 30, 50 );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table LIMIT 30 OFFSET 50;" ), stmt.get_statement() );
}

void SQLiteRetrieveTest::TemporyTest()
{
	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table UNION SELECT * FROM person ORDER BY lastname, age LIMIT 30 OFFSET 50;" ),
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

void SQLiteSimpleSelectTest::NoTableNameTest()
{
    try {
        SimpleSelectStatement( "" );
		CPPUNIT_FAIL( "Exception should have occurred" );
    }
    catch( StatementError& e ) {
        CPPUNIT_ASSERT_EQUAL( string( "*** Error occurred: SimpleSelectStatement invalid without a source name"), e.details() );
    }
}

void SQLiteSimpleSelectTest::SimpleConstructionTest()
{
	SimpleSelectStatement stmt( "table" );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table;" ), stmt.get_statement() );
}

void SQLiteSimpleSelectTest::TableAliasTest()
{
	SimpleSelectStatement stmt( "table", "", "an_alias" );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table AS an_alias;" ), stmt.get_statement() );
}

void SQLiteSimpleSelectTest::OneColumnTest()
{
	SimpleSelectStatement stmt( "table" );

	stmt.addColumn("name");

	CPPUNIT_ASSERT_EQUAL( string( "SELECT name FROM table;" ), stmt.get_statement() );
}

void SQLiteSimpleSelectTest::MultipleColumnTest()
{
	SimpleSelectStatement stmt( "table" );

	stmt.addColumn("last_name");
	stmt.addColumn("first_name");
	stmt.addColumn("age");

	CPPUNIT_ASSERT_EQUAL( string( "SELECT last_name, first_name, age FROM table;" ), stmt.get_statement() );
}

void SQLiteSimpleSelectTest::FilterTest()
{
	SimpleSelectStatement stmt( "table" );

	Expression expr = Expression( Expression("lastname") == "\"jones\"") && Expression( Expression("age") <= 40 );

	stmt.addWhere( expr );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table WHERE ((lastname) == (\"jones\")) and ((age) <= (40));" ), stmt.get_statement() );
}


void SQLiteSimpleSelectTest::GroupByTest()
{
	SimpleSelectStatement stmt( "table" );

	stmt.addGroup( "lastname" );
	stmt.addGroup( "age" );

	stmt.addHaving( Expression( "lastname" ) == "\"Jones\"" );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table GROUP BY lastname, age HAVING (lastname) == (\"Jones\");" ), stmt.get_statement() );
}


void SQLiteSimpleSelectTest::SingleOrderingTermTest()
{
	SimpleSelectStatement stmt( "table" );

	stmt.addOrderingTerm( "lastname" );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table ORDER BY lastname;" ), stmt.get_statement() );
}

void SQLiteSimpleSelectTest::MultipleOrderingTermTest()
{
	SimpleSelectStatement stmt( "table" );

	stmt.addColumn("last_name");
	stmt.addColumn("first_name");
	stmt.addColumn("age");

	stmt.addOrderingTerm( "lastname" );
	stmt.addOrderingTerm( "age" );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT last_name, first_name, age FROM table ORDER BY lastname, age;" ), stmt.get_statement() );
}

void SQLiteSimpleSelectTest::AddLimitTest()
{
	SimpleSelectStatement stmt( "table" );

	stmt.addLimit( 30 );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table LIMIT 30;" ), stmt.get_statement() );
}

void SQLiteSimpleSelectTest::AddLimitAndOffsetTest()
{
	SimpleSelectStatement stmt( "table" );

	stmt.addLimit( 30, 50 );

	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table LIMIT 30 OFFSET 50;" ), stmt.get_statement() );
}

void SQLiteSimpleSelectTest::TemporyTest()
{
	CPPUNIT_ASSERT_EQUAL( string( "SELECT * FROM table ORDER BY lastname, age LIMIT 30 OFFSET 50;" ),
						SimpleSelectStatement( "table" )
							.addLimit( 30, 50)
							.addOrderingTerm( "lastname" )
							.addOrderingTerm( "age" )
							.get_statement() );
}

/**
 * Test class UpdateStatement
 */

void SQLiteUpdateTest::NoTableNameTest()
{
    try {
        UpdateStatement("");
		CPPUNIT_FAIL( "Exception should have occurred" );
    }
    catch( StatementError& e ) {
        CPPUNIT_ASSERT_EQUAL( string( "*** Error occurred: update statement invalid without table name"), e.details() );
    }
}

void SQLiteUpdateTest::NoAssignmentsTest()
{
	UpdateStatement stmt( "persons" );

	CPPUNIT_ASSERT_EQUAL( string( "/* cannot create update statement */;"),  stmt.get_statement() );
}

void SQLiteUpdateTest::TableNameAndSimpleAssignmentsTest()
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	CPPUNIT_ASSERT_EQUAL( string( "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';"), stmt.get_statement() );
}

void SQLiteUpdateTest::TableNameAndStringAssignmentsTest()
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", "'Joe'" );
	stmt.addAssignment( "lastname", "'Blog'" );

	CPPUNIT_ASSERT_EQUAL( string( "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_statement() );
}

void SQLiteUpdateTest::TableNameWithDBNameTest()
{
    UpdateStatement stmt( "persons", "thedb" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	CPPUNIT_ASSERT_EQUAL( string( "UPDATE thedb.persons SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_statement() );
}

void SQLiteUpdateTest::IndexTest()
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	stmt.indexBy( "firstname_idx" );

	CPPUNIT_ASSERT_EQUAL( string( "UPDATE persons INDEXED BY firstname_idx SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_statement() );
}

void SQLiteUpdateTest::ChangeIndexTest()
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	stmt.indexBy( "lastname_idx" );

	CPPUNIT_ASSERT_EQUAL( string( "UPDATE persons INDEXED BY lastname_idx SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_statement() );
}

void SQLiteUpdateTest::ResetIndexTest()
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	stmt.indexBy( "firstname_idx" );

	stmt.indexBy( "" );

	CPPUNIT_ASSERT_EQUAL( string( "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_statement() );
}

void SQLiteUpdateTest::ConditionTest()
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	Expression where_clause(Expression("firstname") == Expression("Jane"));

	stmt.setCondition( where_clause );

	CPPUNIT_ASSERT_EQUAL( string( "UPDATE persons SET firstname = 'Joe', lastname = 'Blog' WHERE (firstname) == (Jane);" ), stmt.get_statement() );
}

void SQLiteUpdateTest::ResetConditionTest()
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	Expression where_clause(Expression("firstname") == Expression("Jane"));

	stmt.setCondition( where_clause );

	stmt.setCondition( EXPR_TRUE );

	CPPUNIT_ASSERT_EQUAL( string( "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_statement() );
}

void SQLiteUpdateTest::ConflictTest()
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( "firstname", Expression("'Joe'") );
	stmt.addAssignment( "lastname", Expression("'Blog'") );

	stmt.setConflictResolution( UpdateStatement::ROLLBACK );

	CPPUNIT_ASSERT_EQUAL( string( "UPDATE OR ROLLBACK persons SET firstname = 'Joe', lastname = 'Blog';" ), stmt.get_statement() );
}

void SQLiteUpdateTest::TemporyTest()
{
	CPPUNIT_ASSERT_EQUAL(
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



void SQLiteDeleteTest::NoTableNameTest()
{
    try {
        DeleteStatement("");
		CPPUNIT_FAIL( "Exception should have occurred" );
    }
    catch( StatementError& e ) {
        CPPUNIT_ASSERT_EQUAL( string( "*** Error occurred: delete statement invalid without table name"), e.details() );
    }
}

void SQLiteDeleteTest::SimpleTest()
{
	DeleteStatement stmt("person");

	CPPUNIT_ASSERT_EQUAL( string( "DELETE FROM person;" ), stmt.get_statement() );
}

void SQLiteDeleteTest::SimpleWithDBNameTest()
{
	DeleteStatement stmt("person", "thedb");

	CPPUNIT_ASSERT_EQUAL( string( "DELETE FROM thedb.person;" ), stmt.get_statement() );
}

void SQLiteDeleteTest::IndexTest()
{
	DeleteStatement stmt("person");

	stmt.indexBy( "firstname_idx" );

	CPPUNIT_ASSERT_EQUAL( string("DELETE FROM person INDEXED BY firstname_idx;"), stmt.get_statement());
}

void SQLiteDeleteTest::ChangeIndexTest()
{
	DeleteStatement stmt("person");

	stmt.indexBy( "firstname_idx" );
	stmt.indexBy( "lastname_idx" );

	CPPUNIT_ASSERT_EQUAL( string("DELETE FROM person INDEXED BY lastname_idx;"), stmt.get_statement());
}

void SQLiteDeleteTest::ResetIndexTest()
{
	DeleteStatement stmt("person");

	stmt.indexBy( "firstname_idx" );
	stmt.indexBy( "" );

	CPPUNIT_ASSERT_EQUAL( string("DELETE FROM person;"), stmt.get_statement() );
}

void SQLiteDeleteTest::ConditionTest()
{
	DeleteStatement stmt("person");

	stmt.setCondition( Expression( "lastname" ) == Expression( "Doe" ) );

	CPPUNIT_ASSERT_EQUAL( string("DELETE FROM person WHERE (lastname) == (Doe);"),  stmt.get_statement() );
}

void SQLiteDeleteTest::ResetConditionTest()
{
	DeleteStatement stmt("person");

	stmt.setCondition( Expression( "lastname" ) == Expression( "Doe" ) );
	stmt.setCondition( Expression( EXPR_TRUE ) );

	CPPUNIT_ASSERT_EQUAL( string("DELETE FROM person;"), stmt.get_statement() );
}

void SQLiteDeleteTest::EverythingTest()
{
	DeleteStatement stmt("person", "thedb");

	stmt.indexBy( "firstname_idx" );
	stmt.setCondition( Expression( "lastname" ) == Expression( "Doe" ) );

	CPPUNIT_ASSERT_EQUAL( string("DELETE FROM thedb.person INDEXED BY firstname_idx WHERE (lastname) == (Doe);"), stmt.get_statement() );
}

void SQLiteDeleteTest::TemporyTest()
{
	CPPUNIT_ASSERT_EQUAL(
		string( "DELETE FROM thedb.person INDEXED BY firstname_idx WHERE (lastname) == (Doe);" ),
		DeleteStatement("person", "thedb")
			.indexBy( "firstname_idx" )
			.setCondition( Expression( "lastname" ) == Expression( "Doe" ) )
			.get_statement()
	);
}


