/*
 * Copyright 2022 Alwin Leerling <dna.leerling@gmail.com>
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

#include "test_compilation.h"

#include "sqliteaccess.h"

CPPUNIT_TEST_SUITE_REGISTRATION( CompilationTest );

void CompilationTest::setUp()
{
	try {
        conn = new SQLiteConnection( "test_compilation.db" );
	}
	catch( SQLiteAccessError& e ) {
		CPPUNIT_FAIL( e.details() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown." );
	}
}

void CompilationTest::tearDown()
{
	delete conn;
	remove("test_compilation.db");
}


void CompilationTest::valid_statement_should_compile()
{
	try {
	    SQLiteStatementString temp("create table if not exists person(name text, lastname text, age integer)");
		SQLiteCompiledStatement* statement = conn->compile( temp );
		delete statement;
	}
	catch( SQLiteAccessError& e ) {
		CPPUNIT_FAIL( "SQLiteAccessError exception occurred compiling a valid statement" );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown compiling a valid statement" );
	}
}

void CompilationTest::invalid_statement_should_fail()
{
	try {
	    SQLiteStatementString temp("this is wrong");
		conn->compile( temp );

		CPPUNIT_FAIL( "Exception should have occurred whilst processing an invalid statement");
	}
	catch( SQLiteAccessError& e ) {
		// 1 : syntax error
		CPPUNIT_ASSERT_EQUAL( 1, e.what() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected SQLiteAccessError" );
	}
}

void CompilationTest::empty_statement_should_fail()
{
	try {
	    SQLiteStatementString temp("");
		conn->compile(temp);

        // SQLite does not regard an empty statement as an error, but our toolkit throws an exception
		CPPUNIT_FAIL( "Exception should have occurred whilst processing an empty statement");
	}
	catch( SQLiteAccessError& e ) {
		CPPUNIT_ASSERT_EQUAL( 0, e.what() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected SQLiteAccessError" );
	}
}

/*
 Incomplete statements are still unclear. If a statement is only missing a semi-colon sqlite parses the string without errors
 If the statement is only half there ( say "create table if no" it throws a syntax error
 Should test at a later stage is a missing semi-colon results in executable byte code or not

void CompilationTest::CompileIncompleteStatementTest()
{
	// Compile an incomplete statement
	try {
		conn->compile( "create table if not exists person(name text, lastname text, age integer)" );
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

void CompilationTest::comment_only_statement_should_fail()
{
	try {
	    SQLiteStatementString temp("/* this is a comment only statement*/");
		conn->compile( temp );

        // Our toolkit is a bit stricter than SQLite. The toolkit will throw an exception
		CPPUNIT_FAIL( "Exception should have occurred whilst processing an comment only statement");
	}
	catch( SQLiteAccessError& e ) {
		CPPUNIT_ASSERT_EQUAL( 0, e.what() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected SQLiteAccessError" );
	}
}
