/*
 * gtest_compilation.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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

#include "sqliteaccess.h"

class CompilationTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        conn = new SQLiteConnection( "test_compilation.db" );
    };

    void TearDown() override
    {
        delete conn;
        remove("test_compilation.db");
    };
    
    SQLiteConnection * conn;
};

TEST_F( CompilationTest, valid_statement_should_compile )
{
	try {
		SQLiteStatementString temp("create table if not exists person(name text, lastname text, age integer)");
		SQLiteCompiledStatement* statement = conn->compile( temp );
		delete statement;
	}
	catch( SQLiteAccessError& e ) {
		FAIL() << "SQLiteAccessError exception occurred compiling a valid statement";
	}
	catch( ... ) {
		FAIL() << "Unknown exception thrown compiling a valid statement";
	}
}

TEST_F( CompilationTest, invalid_statement_should_fail )
{
	try {
		SQLiteStatementString temp("this is wrong");
		conn->compile( temp );

		FAIL() << "Exception should have occurred whilst processing an invalid statement";
	}
	catch( SQLiteAccessError& e ) {
		// 1 : syntax error
		EXPECT_EQ( 1, e.what() );
	}
	catch( ... ) {
		FAIL() << "Unknown exception thrown. Expected SQLiteAccessError" ;
	}
}

TEST_F( CompilationTest, empty_statement_should_fail )
{
	try {
		SQLiteStatementString temp("");
		conn->compile(temp);

		// SQLite does not regard an empty statement as an error, but our toolkit throws an exception
		FAIL() << "Exception should have occurred whilst processing an empty statement";
	}
	catch( SQLiteAccessError& e ) {
		EXPECT_EQ( 0, e.what() );
	}
	catch( ... ) {
		FAIL() << "Unknown exception thrown. Expected SQLiteAccessError";
	}
}

/*
 Incomplete statements are still unclear. If a statement is only missing a semi-colon sqlite parses the string without errors
 If the statement is only half there ( say "create table if no" it throws a syntax error
 Should test at a later stage is a missing semi-colon results in executable byte code or not

TEST_F( CompilationTest, CompileIncompleteStatementTest )
{
	// Compile an incomplete statement
	try {
		conn->compile( "create table if not exists person(name text, lastname text, age integer)" );
		FAIL() << "Exception should have occured whilst processing an incomplete statement";
	}
	catch( SQLiteError e ) {
		// SQLite does not regard an empty statement as an error, but our toolkit
		// throws an exception
		EXPECT_EQ( 0, e.status() );
	}
	//catch( ... ) {
	//	FAIL() << "Should have cought a SQLError Exception";
	//}
}
*/

TEST_F( CompilationTest, comment_only_statement_should_fail )
{
	try {
		SQLiteStatementString temp("/* this is a comment only statement*/");
		conn->compile( temp );

		// Our toolkit is a bit stricter than SQLite. The toolkit will throw an exception
		FAIL() << "Exception should have occurred whilst processing an comment only statement";
	}
	catch( SQLiteAccessError& e ) {
		EXPECT_EQ( 0, e.what() );
	}
	catch( ... ) {
		FAIL() << "Unknown exception thrown. Expected SQLiteAccessError";
	}
}
