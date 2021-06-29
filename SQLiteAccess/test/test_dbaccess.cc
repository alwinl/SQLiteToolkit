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

#include "test_dbaccess.h"

#include "dbacces.h"

using namespace std;

CPPUNIT_TEST_SUITE_REGISTRATION( DBAccesErrorTest );

/**------------------------------------------------------------------------------------------------
 * \brief Test Error throwing
 *
 * What happens if we throw a properly initialised error object.
 */
void DBAccesErrorTest::CheckThrow()
{
    try {
        throw DBAccesError( 0, "a string" );
		CPPUNIT_FAIL( "Exception should have occurred" );
    }
    catch( DBAccesError& e ) {
        CPPUNIT_ASSERT_EQUAL( 0, e.what() );
        CPPUNIT_ASSERT_EQUAL( string( "*** Error occurred: a string (code: 0)" ), e.details() );
    }
    catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
    }
}

/**------------------------------------------------------------------------------------------------
 * \brief Test Error throwing
 *
 * What happens if we throw an error object with an empty string.
 */
void DBAccesErrorTest::CheckEmptyString()
{
    try {
        throw DBAccesError( 0, "" );
		CPPUNIT_FAIL( "Exception should have occurred" );
    }
    catch( DBAccesError& e ) {
        CPPUNIT_ASSERT_EQUAL( 0, e.what() );
        CPPUNIT_ASSERT_EQUAL( string( "*** Error occurred:  (code: 0)" ), e.details() );
    }
    catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
    }
}

/**------------------------------------------------------------------------------------------------
 * \brief Test Error throwing
 *
 * What happens if we throw an error object with a negative error.
 */
void DBAccesErrorTest::CheckNegativeCode()
{
    try {
        throw DBAccesError( -1, "negative error" );
		CPPUNIT_FAIL( "Exception should have occurred" );
    }
    catch( DBAccesError& e ) {
        CPPUNIT_ASSERT_EQUAL( -1, e.what() );
        CPPUNIT_ASSERT_EQUAL( string( "*** Error occurred: negative error (code: -1)" ), e.details() );
    }
    catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
    }
}

/**------------------------------------------------------------------------------------------------
 * \brief Test Error throwing
 *
 * What happens if we throw an error object with a positive error.
 */
void DBAccesErrorTest::CheckPositiveCode()
{
    try {
        throw DBAccesError( 1056, "positive error" );
		CPPUNIT_FAIL( "Exception should have occurred" );
    }
    catch( DBAccesError& e ) {
        CPPUNIT_ASSERT_EQUAL( 1056, e.what() );
        CPPUNIT_ASSERT_EQUAL( string( "*** Error occurred: positive error (code: 1056)" ), e.details() );
    }
    catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown. Expected DBAccesError" );
    }
}

