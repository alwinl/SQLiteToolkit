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
 */

#include "test_sqliteconnection.h"

#include "sqliteaccess.h"

CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteConnectionTest );

void SQLiteConnectionTest::ConstructValidNameTest()
{
	try {
		SQLiteConnection ValidName( "test.db" );
        remove( "test.db" );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Exception occurred on trying to create a db with a valid name" );
	}
}

void SQLiteConnectionTest::ConstructInvalidNameTest()
{
	try {
		SQLiteConnection InvalidDBName("/");
		CPPUNIT_FAIL( "Exception should have occurred on trying to create a db with an invalid name" );
	}
	catch( SQLiteAccessError& e ) {
	    // success
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected SQLiteAccessError" );
	}

}

void SQLiteConnectionTest::ConstructEmptyNameTest()
{
	try {
		SQLiteConnection EmptyDBName("");

		CPPUNIT_FAIL( "Exception should have occurred on trying to create a db with an empty name" );
	}
	catch( SQLiteAccessError& e ) {
        CPPUNIT_ASSERT_EQUAL( std::string( "*** Error occurred: Empty database file name (code: 0)" ), e.details() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected SQLiteAccessError" );
	}
}


