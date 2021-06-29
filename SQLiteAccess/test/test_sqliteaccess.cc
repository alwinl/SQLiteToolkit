/*
 * Copyright 2013 Alwin Leerling <dna.leerling@gmail.com>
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
    @file test_sqliteaccess.cpp Test the access classes

	Classes tested:
		SQLiteError
		SQLiteCompiledStatement
		SQLiteConnection
		SQLiteStatement
 **/

#include "test_sqliteaccess.h"

CPPUNIT_TEST_SUITE_REGISTRATION( SQLStatementTest );
CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteConnectionTest );
CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteCompiledStatementTest );

#include "sqliteaccess.h"
#include "dbacces.h"

#include <cstdio>
#include <string.h>

using namespace std;


/**------------------------------------------------------------------------------------------------
 * \brief Test Statement building capabilities
 *
 * In order to do any useful work we have to be able to construct SQL strings.
 *
 */
void SQLStatementTest::ValidStringTest()
{
	SQLStatementString aStatement("this is the string");

	CPPUNIT_ASSERT_EQUAL( string( "this is the string;" ), aStatement.get_statement() );
}


/**------------------------------------------------------------------------------------------------
 * \brief Remove our test database after running a test
 *
 *  To test connections we need a database to connect to. This database needs to be deleted once
 *  the test has run.
 */
void SQLiteConnectionTest::tearDown()
{
	remove( "test.db" );
}

/**------------------------------------------------------------------------------------------------
 * \brief Test database creation
 *
 *  What happens if we try to create a valid database.
 */
void SQLiteConnectionTest::ConstructValidNameTest()
{
	try {
		SQLiteConnection ValidName( "test.db" );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Exception occurred on trying to create a db with a valid name" );
	}
}

/**------------------------------------------------------------------------------------------------
 * \brief Test database creation
 *
 *  What happens if we try to create a database with an invalid name.
 */
void SQLiteConnectionTest::ConstructInvalidNameTest()
{
	try {
		SQLiteConnection EmptyDBName("/");
		CPPUNIT_FAIL( "Exception should have occurred on trying to create a db with an invalid name" );
	}
	catch( DBAccesError& e ) {
	    // success
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
	}

}

/**------------------------------------------------------------------------------------------------
 * \brief Test database creation
 *
 *  What happens if we try to create a database with an empty name.
 */
void SQLiteConnectionTest::ConstructEmptyNameTest()
{
	try {
		SQLiteConnection EmptyDBName("");

		CPPUNIT_FAIL( "Exception should have occurred on trying to create a db with an empty name" );
	}
	catch( DBAccesError& e ) {
        CPPUNIT_ASSERT_EQUAL( string( "*** Error occurred: Empty database file name (code: 0)" ), e.details() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
	}
}


/**------------------------------------------------------------------------------------------------
 * \brief Test if we can compile statements
 *
 * Compiling a valid statement on a properly initialised database connection should succeed
 */
void SQLiteConnectionTest::CompileValidStatementTest()
{
	SQLiteConnection conn( "test.db" );

	// Compile a valid statement
	try {
	    SQLStatementString temp = SQLStatementString("create table if not exists person(name text, lastname text, age integer)");
		SQLCompiledStatement* set = conn.compile( temp );
		delete set;
	}
	catch( DBAccesError& e ) {
		CPPUNIT_FAIL( "DBAccesError exception occurred compiling a valid statement" );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown compiling a valid statement" );
	}
}

/**------------------------------------------------------------------------------------------------
 * \brief Test if we can compile invalid statements
 *
 * If we try to compile an invalid statement, it should throw a syntax error exception
 */
void SQLiteConnectionTest::CompileInvalidStatementTest()
{
	SQLiteConnection conn( "test.db" );

	// Compile an invalid statement
	try {
	    SQLStatementString temp = SQLStatementString("this is wrong");
		conn.compile( temp );

		CPPUNIT_FAIL( "Exception should have occurred whilst processing an invalid statement");
	}
	catch( DBAccesError& e ) {
		// 1 : syntax error
		CPPUNIT_ASSERT_EQUAL( 1, e.what() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
	}
}

/**------------------------------------------------------------------------------------------------
 * \brief Test if we can compile empty statements
 *
 * If we try to compile an empty statement, our toolkit throws an exception
 */
void SQLiteConnectionTest::CompileEmptyStatementTest()
{
	SQLiteConnection conn( "test.db" );

	// Compile an empty statement
	try {
	    SQLStatementString temp = SQLStatementString("");
		conn.compile(temp);

		CPPUNIT_FAIL( "Exception should have occurred whilst processing an empty statement");
	}
	catch( DBAccesError& e ) {
		// SQLite does not regard an empty statement as an error, but our toolkit
		// throws an exception
		CPPUNIT_ASSERT_EQUAL( 0, e.what() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
	}
}

/*
 Incomplete statements are still unclear. If a statement is only missing a semi-colon sqlite parses the string without errors
 If the statement is only half there ( say "create table if no" it throws a syntax error
 Should test at a later stage is a missing semi-colon results in executable byte code or not

void SQLiteConnectionTest::CompileIncompleteStatementTest()
{
	SQLiteConnection conn( "test.db" );

	// Compile an incomplete statement
	try {
		SQLiteCompiledStatement set = conn.compile( "create table if not exists person(name text, lastname text, age integer)" );
		CPPUNIT_FAIL( "Exception should have occured whilst processing an incomplete statement");
	}
	catch( SQLiteError e ) {
		// SQLite does not regard an empty statement as an error, but our toolkit
		// throws an exception
		cout << "status code: " << e.status() << endl;
		CPPUNIT_ASSERT( e.status() == 0 );
	}
	//catch( ... ) {
	//	CPPUNIT_FAIL( "Should have cought a SQLError Exception" );
	//}
}
*/
/**------------------------------------------------------------------------------------------------
 * \brief What about comment statements
 *
 * Our toolkit is a bit stricter than SQLite. The toolkit will throw an exception
 */
void SQLiteConnectionTest::CompileCommentOnlyStatementTest()
{
	SQLiteConnection conn( "test.db" );

	// Compile a comment only statement
	try {
	    SQLStatementString temp = SQLStatementString("/* this is a comment only statement*/");
		conn.compile( temp );

		CPPUNIT_FAIL( "Exception should have occurred whilst processing an comment only statement");
	}
	catch( DBAccesError& e ) {
		// SQLite does not regard an empty statement as an error, but our toolkit
		// throws an exception
		CPPUNIT_ASSERT_EQUAL( 0, e.what() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
	}
}

///------------------------------------------------------------------------------------------------

struct tagPersonRecord {
	string firstname;
	string lastname;
	int age;
	double height;
	char picture[4];
} personrecords[] = {
	{ "John",   "Doe", 49, 180.25, { 0x01, 0x02, 0x03, 0x04 },	},
	{ "Jane",   "Doe", 44, 170.65, { 0x05, 0x06, 0x07, 0x08 },	},
	{ "Junior", "Doe",  7, 120.45, { 0x09, 0x10, 0x11, 0x12 },	},
};


/**------------------------------------------------------------------------------------------------
 * \brief
 *
 *  To test the SQLiteCompiledStatement class we need to create a test database
 *  with a table.
 */
void SQLiteCompiledStatementTest::setUp()
{
	try {
        conn = new SQLiteConnection( "test_statement.db" );

	    SQLStatementString temp = SQLStatementString("create table if not exists persons (firstname text, lastname text, age integer, height double, picture blob)");
		SQLCompiledStatement * statement = conn->compile( temp );

		statement->step();

		delete statement;
	}
	catch( DBAccesError& e ) {
		CPPUNIT_FAIL( e.details() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown." );
	}
}

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 * Clean up the mess we made
 */
void SQLiteCompiledStatementTest::tearDown()
{
	delete conn;
	remove("test_statement.db");
}

/**------------------------------------------------------------------------------------------------
 * \brief Construct parametrised statements and execute them.
 *
 * First insert a couple of records in a table.
 * Next retrieve inserted records and read them into record variables.
 * Then compare what was written with what was read.
 */
void SQLiteCompiledStatementTest::ParameterTest()
{
	try {
	    SQLStatementString insert_sql = SQLStatementString("insert into persons (firstname, lastname, age, height, picture) values ($FNAME, $LNAME, $AGE, $HEIGHT, $PICTURE)");
		SQLCompiledStatement * insert_statement = conn->compile( insert_sql );

		for( unsigned int i=0; i< (sizeof(personrecords)/sizeof(personrecords[0])); i++ ) {
			insert_statement->set_parameter(string("$FNAME"), personrecords[i].firstname);
			insert_statement->set_parameter(string("$LNAME"), personrecords[i].lastname);
			insert_statement->set_parameter(string("$AGE"), personrecords[i].age );
			insert_statement->set_parameter(string("$HEIGHT"), personrecords[i].height );
			insert_statement->set_parameter(string("$PICTURE"), personrecords[i].picture, 4 );

            CPPUNIT_ASSERT( insert_statement->step() == 1 );

			insert_statement->rewind();
		}

		delete insert_statement;

	    SQLStatementString select_sql = SQLStatementString("select * from persons");
		SQLCompiledStatement * select_statement = conn->compile( select_sql );

		unsigned int i = 0;
		while( select_statement->step() ) {

            struct tagPersonRecord aPerson;

			select_statement->read("firstname", aPerson.firstname);
			select_statement->read("lastname", aPerson.lastname);
			select_statement->read("height", &aPerson.height);
			select_statement->read("age", &aPerson.age);
			select_statement->read("picture", aPerson.picture, 4);

			CPPUNIT_ASSERT_EQUAL( personrecords[i].firstname, aPerson.firstname );
			CPPUNIT_ASSERT_EQUAL( personrecords[i].lastname, aPerson.lastname );
			CPPUNIT_ASSERT_EQUAL( personrecords[i].height, aPerson.height );
			CPPUNIT_ASSERT_EQUAL( personrecords[i].age, aPerson.age );
			CPPUNIT_ASSERT_EQUAL( 0, memcmp( aPerson.picture, personrecords[i].picture, 4) );

			i++;
		}

		delete select_statement;

		CPPUNIT_ASSERT_EQUAL( (unsigned int)3, i );
	}
	catch( DBAccesError& e ) {
		CPPUNIT_FAIL( e.details() );
	}
}
