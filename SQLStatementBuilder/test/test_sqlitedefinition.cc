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
    @file test_sqlitedefinition.cpp Test the  classes

	Classes tested:
 **/

#include "test_sqlitedefinition.h"

CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteCreateTableTest );
CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteCreateIndexStatementTest );
CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteCreateViewStatementTest );
CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteCreateTriggerStatementTest );
CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteDropStatementTest );
CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteTransactionStatementTest );
CPPUNIT_TEST_SUITE_REGISTRATION( ColumnDefTest );


#include "../src/SQLStatementBuilder.h"

using namespace std;



void SQLiteDropStatementTest::NoTableNameTest()
{
	try {
		DropTableStatement stmt( "" );

		stmt.get_statement();

		CPPUNIT_FAIL( "Exception should have been generated" );
	}
	catch( StatementError& e ) {
		CPPUNIT_ASSERT_EQUAL( std::string("*** Error occurred: No drop object name defined"), e.details() );
	}
}

void SQLiteDropStatementTest::SimpleTableTest()
{
	CPPUNIT_ASSERT_EQUAL( string("DROP TABLE IF EXISTS DropObject;"), DropTableStatement( "DropObject" ).get_statement() );
}

void SQLiteDropStatementTest::SimpleIndexTest()
{
	CPPUNIT_ASSERT_EQUAL( string("DROP INDEX IF EXISTS DropObject;"), DropIndexStatement( "DropObject" ).get_statement() );
}

void SQLiteDropStatementTest::SimpleTriggerTest()
{
	CPPUNIT_ASSERT_EQUAL( string("DROP TRIGGER IF EXISTS DropObject;"), DropTriggerStatement( "DropObject" ).get_statement() );
}

void SQLiteDropStatementTest::SimpleViewTest()
{
	CPPUNIT_ASSERT_EQUAL( string("DROP VIEW IF EXISTS DropObject;"), DropViewStatement( "DropObject" ).get_statement() );
}

void SQLiteDropStatementTest::DatabaseNameTest()
{
	CPPUNIT_ASSERT_EQUAL( string("DROP VIEW IF EXISTS theDB.DropObject;"), DropViewStatement( "DropObject", true, "theDB" ).get_statement() );
}

void SQLiteDropStatementTest::IfExistTest()
{
	CPPUNIT_ASSERT_EQUAL( string("DROP VIEW DropObject;"), DropViewStatement( "DropObject", false ).get_statement() );
}

void SQLiteDropStatementTest::IfNotExistTest()
{
	CPPUNIT_ASSERT_EQUAL( string("DROP INDEX IF EXISTS DropObject;"), DropIndexStatement( "DropObject", true ).get_statement() );
}

void SQLiteTransactionStatementTest::BeginTransactionTest()
{
	CPPUNIT_ASSERT_EQUAL( string("BEGIN TRANSACTION;"), BeginTransactionStatement().get_statement()  );
}

void SQLiteTransactionStatementTest::BeginDeferedTransactionTest()
{
	CPPUNIT_ASSERT_EQUAL( string("BEGIN DEFERED TRANSACTION;"), DeferedTransactionStatement().get_statement() );
}

void SQLiteTransactionStatementTest::BeginImediateTransactionTest()
{
	CPPUNIT_ASSERT_EQUAL( string("BEGIN IMMEDIATE TRANSACTION;"), ImmediateTransactionStatement().get_statement() );
}

void SQLiteTransactionStatementTest::BeginExclusiveTransactionTest()
{
	CPPUNIT_ASSERT_EQUAL( string("BEGIN EXCLUSIVE TRANSACTION;"),  ExclusiveTransactionStatement().get_statement() );
}

void SQLiteTransactionStatementTest::CommitTransactionTest()
{
	CPPUNIT_ASSERT_EQUAL( string("COMMIT TRANSACTION;"), CommitTransactionStatement().get_statement() );
}

void SQLiteTransactionStatementTest::ReleaseTransactionTest()
{
	CPPUNIT_ASSERT_EQUAL( string("RELEASE thispoint;"), ReleasepointTransactionStatement().set_savepoint_name("thispoint").get_statement() );
}

void SQLiteTransactionStatementTest::RollbackTransactionTest()
{
	CPPUNIT_ASSERT_EQUAL( string("ROLLBACK TRANSACTION;"), RollbackTransactionStatement().get_statement() );
}

void SQLiteTransactionStatementTest::RollbackToPointTest()
{
	CPPUNIT_ASSERT_EQUAL( string("ROLLBACK TRANSACTION TO thispoint;"), RollbackTransactionStatement().set_savepoint_name("thispoint").get_statement() );
}

void SQLiteTransactionStatementTest::InvalidSavePointConstructionTest()
{
	try {
		SavepointTransactionStatement().get_statement();
		CPPUNIT_FAIL( "Exception should have been generated" );
	}
	catch( StatementError& e ) {
		CPPUNIT_ASSERT_EQUAL( std::string("*** Error occurred: No Savepoint name defined"), e.details() );
	}
}

void SQLiteTransactionStatementTest::SavePointTest()
{
	CPPUNIT_ASSERT_EQUAL( string("SAVEPOINT thispoint;"), SavepointTransactionStatement().set_savepoint_name("thispoint").get_statement() );
}

void SQLiteTransactionStatementTest::InvalidSavePointTest()
{
	try {
		SavepointTransactionStatement().set_savepoint_name("thispoint").set_savepoint_name("").get_statement();
		CPPUNIT_FAIL( "Exception should have been generated" );
	}
	catch( StatementError& e ) {
		CPPUNIT_ASSERT_EQUAL( std::string("*** Error occurred: No Savepoint name defined"), e.details() );
	}
}

void ColumnDefTest::create_a_simple_column()
{
	ColumnDef simple_column( "simple", "integer" );

	CPPUNIT_ASSERT_EQUAL( string("simple integer"), string(simple_column) );
}

