/*
 * Copyright 2021 Alwin Leerling <dna.leerling@gmail.com>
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

#include "test_mariadbconnection.h"

#include "mariadbconnection.h"

#include "mysqld_error.h"


CPPUNIT_TEST_SUITE_REGISTRATION( MariaDBConnectionTest );

void MariaDBConnectionTest::ConnectToValidDBTest()
{
	try {
		MariaDBConnection::ConnectionData conn_data;

		conn_data.host = "mtihani";
		conn_data.user = "alwin";
		conn_data.passwd = "kahawa";
		conn_data.db = "access_test";
		conn_data.port = 3306;

		MariaDBConnection conn( conn_data );
	}
	catch( DBAccesError& e ) {
		CPPUNIT_FAIL( e.details() );
	}

	CPPUNIT_ASSERT( true );
}

void MariaDBConnectionTest::ConnectToDBWithNoName()
{
	try {
		MariaDBConnection::ConnectionData conn_data;

		conn_data.host = "mtihani";
		conn_data.user = "alwin";
		conn_data.passwd = "kahawa";
		conn_data.db = "";
		conn_data.port = 3306;

		MariaDBConnection conn( conn_data );

		CPPUNIT_FAIL( "Exception should have occurred on trying to connecting database with no name" );
	}
	catch( DBAccesError& e ) {
	    CPPUNIT_ASSERT_EQUAL( ER_NO_DB_ERROR, e.what() );
        CPPUNIT_ASSERT_EQUAL( std::string( "*** Error occurred: No database selected (code: 1046)" ), e.details() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
	}
}

void MariaDBConnectionTest::ConnectToDBWithInvalidName()
{
	try {
		MariaDBConnection::ConnectionData conn_data;

		conn_data.host = "mtihani";
		conn_data.user = "alwin";
		conn_data.passwd = "kahawa";
		conn_data.db = "/";
		conn_data.port = 3306;

		MariaDBConnection conn( conn_data );

		CPPUNIT_FAIL( "Exception should have occurred on trying to connecting to database '/'" );
	}
	catch( DBAccesError& e ) {
	    CPPUNIT_ASSERT_EQUAL( ER_BAD_DB_ERROR, e.what() );
        CPPUNIT_ASSERT_EQUAL( std::string( "*** Error occurred: Unknown database '/' (code: 1049)" ), e.details() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
	}
}

void MariaDBConnectionTest::ConnectToNonExistingDBTest()
{
	try {
		MariaDBConnection::ConnectionData conn_data;

		conn_data.host = "mtihani";
		conn_data.user = "alwin";
		conn_data.passwd = "kahawa";
		conn_data.db = "does_not_exist";
		conn_data.port = 3306;

		MariaDBConnection conn( conn_data );

		CPPUNIT_FAIL( "Exception should have occurred on trying to connect a non existing database" );
	}
	catch( DBAccesError& e ) {
	    CPPUNIT_ASSERT_EQUAL( ER_BAD_DB_ERROR, e.what() );
        CPPUNIT_ASSERT_EQUAL( std::string( "*** Error occurred: Unknown database 'does_not_exist' (code: 1049)" ), e.details() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
	}
}

void MariaDBConnectionTest::ConnectUsingInvalidPassword()
{
	try {
		MariaDBConnection::ConnectionData conn_data;

		conn_data.host = "mtihani";
		conn_data.user = "alwin";
		conn_data.passwd = "invalid";
		conn_data.db = "access_test";
		conn_data.port = 3306;

		MariaDBConnection conn( conn_data );

		CPPUNIT_FAIL( "Exception should have occurred on trying to connect with an invalid password" );
	}
	catch( DBAccesError& e ) {
	    CPPUNIT_ASSERT_EQUAL( ER_ACCESS_DENIED_ERROR, e.what() );
        CPPUNIT_ASSERT_EQUAL( std::string( "*** Error occurred: Access denied for user 'alwin'@'maendeleo.fritz.box' (using password: YES) (code: 1045)" ), e.details() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
	}
}

void MariaDBConnectionTest::ConnectToWrongHost()
{
	try {
		MariaDBConnection::ConnectionData conn_data;

		conn_data.host = "mke";
		conn_data.user = "alwin";
		conn_data.passwd = "kahawa";
		conn_data.db = "access_test";
		conn_data.port = 3306;

		MariaDBConnection conn( conn_data );

		CPPUNIT_FAIL( "Exception should have occurred on trying to connect to an invalid host" );
	}
	catch( DBAccesError& e ) {
        CPPUNIT_ASSERT_EQUAL( std::string( "*** Error occurred: Can't connect to server on 'mke' (111) (code: 2002)" ), e.details() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
	}
}

DBConnection * MariaDBConnectionTest::make_access_test_connection()
{
	try {
		MariaDBConnection::ConnectionData conn_data;

		conn_data.host = "mtihani";
		conn_data.user = "alwin";
		conn_data.passwd = "kahawa";
		conn_data.db = "access_test";
		conn_data.port = 3306;

		DBConnection * conn = new MariaDBConnection( conn_data );

		return conn;
	}
	catch( DBAccesError& e ) {
		CPPUNIT_FAIL( e.details() );
	}
}


void MariaDBConnectionTest::CompileValidStatementTest()
{
    DBConnection * conn = make_access_test_connection();

    try {
        SQLStatementString temp = SQLStatementString("select * from access_test.persons");
        conn->compile( temp );
    }

	catch( DBAccesError& e ) {
		CPPUNIT_FAIL( e.details() );
	}
	catch( ... ) {
	    CPPUNIT_FAIL( "unknown exception thrown" );
	}

    delete conn;
}

void MariaDBConnectionTest::CompileInvalidStatementTest()
{
    DBConnection * conn = make_access_test_connection();

	try {
	    SQLStatementString temp = SQLStatementString("this is wrong");
		conn->compile( temp );

		CPPUNIT_FAIL( "Exception should have occurred whilst processing an invalid statement");
	}
	catch( DBAccesError& e ) {
		CPPUNIT_ASSERT_EQUAL( ER_PARSE_ERROR, e.what() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
	}

    delete conn;
}
void MariaDBConnectionTest::CompileEmptyStatementTest()
{
    DBConnection * conn = make_access_test_connection();

	try {
	    SQLStatementString temp = SQLStatementString("");
		conn->compile( temp );

		CPPUNIT_FAIL( "Exception should have occurred whilst processing an empty statement");
	}
	catch( DBAccesError& e ) {
		CPPUNIT_ASSERT_EQUAL( ER_EMPTY_QUERY, e.what() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
	}

    delete conn;
}

void MariaDBConnectionTest::CompileIncompleteStatementTest()
{
    DBConnection * conn = make_access_test_connection();

    try {
        SQLStatementString temp = SQLStatementString("select * fro");
        conn->compile( temp );
    }

	catch( DBAccesError& e ) {
	    CPPUNIT_ASSERT_EQUAL( ER_PARSE_ERROR, e.what() );
	}
	catch( ... ) {
	    CPPUNIT_FAIL( "unknown exception thrown" );
	}

    delete conn;
}

void MariaDBConnectionTest::CompileCommentOnlyStatementTest()
{
    DBConnection * conn = make_access_test_connection();

	try {
	    SQLStatementString temp = SQLStatementString("/* this is a comment only statement*/");
		conn->compile( temp );

		CPPUNIT_FAIL( "Exception should have occurred whilst processing an comment only statement");
	}
	catch( DBAccesError& e ) {
		CPPUNIT_ASSERT_EQUAL( ER_UNSUPPORTED_PS, e.what() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
	}

    delete conn;
}
