/*
 * Copyright 2019 Alwin Leerling <dna.leerling@gmail.com>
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

#include "test_mariadbaccess.h"

#include "mariadbaccess.h"
#include "dbacces.h"

#include "mysqld_error.h"

CPPUNIT_TEST_SUITE_REGISTRATION( MariaDBAccessTest );

void MariaDBAccessTest::ConstructorTest()
{
	try {
		MariaDBConnection::ConnectionData conn_data;

		conn_data.host = "mtihani";
		conn_data.user = "alwin";
		conn_data.passwd = "2ZEsmtyA2TtYJQx";
		conn_data.db = "access_test";
		conn_data.port = 3306;
		MariaDBConnection conn( conn_data );
	}
	catch( DBAccesError& e ) {
		CPPUNIT_ASSERT( false );
	}

	CPPUNIT_ASSERT( true );
}

void MariaDBAccessTest::JamboAccess()
{
	try {
		MariaDBConnection::ConnectionData conn_data;

		conn_data.host = "jambo";
		conn_data.user = "alwin";
		conn_data.passwd = "2ZEsmtyA2TtYJQx";
		conn_data.db = "access_test";
		conn_data.port = 3306;
		MariaDBConnection conn( conn_data );
	}
	catch( DBAccesError& e ) {

		CPPUNIT_FAIL( e.details() );
	}

	CPPUNIT_ASSERT( true );
}

void MariaDBAccessTest::InvalidPasswdTest()
{
	try {
		MariaDBConnection::ConnectionData conn_data;

		conn_data.host = "mtihani";
		conn_data.user = "alwin";
		conn_data.passwd = "1ZEsmtyA2TtYJQx";
		conn_data.db = "access_test";
		conn_data.port = 3306;
		MariaDBConnection conn( conn_data );

		CPPUNIT_FAIL( "Exception should have occurred whilst connecting to the database" );
	}
	catch( DBAccesError& e ) {
		CPPUNIT_ASSERT_EQUAL( ER_ACCESS_DENIED_ERROR, e.what() );
	}
}
