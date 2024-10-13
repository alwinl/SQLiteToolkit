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

#include "test_mariadbstatement.h"

#include "mariadbconnection.h"
#include "dbacces.h"

#include "mysqld_error.h"

CPPUNIT_TEST_SUITE_REGISTRATION( MariaDBStatementTest );


void MariaDBStatementTest::setUp()
{
    DBStatement * statement = nullptr;

	try {
		MariaDBConnection::ConnectionData conn_data;

		conn_data.host = "mtihani";
		conn_data.user = "alwin";
		conn_data.passwd = "kahawa";
		conn_data.db = "access_test";
		conn_data.port = 3306;
		conn = new MariaDBConnection( conn_data );

	    SQLStatementString temp = SQLStatementString("create table if not exists employees (firstname text, lastname text, age integer, height double, picture blob)");
		statement = conn->compile( temp );

		statement->step();

	}
	catch( DBAccesError& e ) {

		CPPUNIT_FAIL( e.details() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown." );
	}

	delete statement;
}

void MariaDBStatementTest::tearDown()
{
	delete conn;
}

void MariaDBStatementTest::ConstructDB()
{
    CPPUNIT_ASSERT( true );
/*
	try {
		SQLStatementString the_query( "CREATE DATABASE TEST;");

		DBStatement * statemnt = conn->compile( the_query );
		statemnt->step();

		delete statemnt;
	}
	catch( DBAccesError& e ) {

		CPPUNIT_FAIL( e.details() );
	}
*/
}


