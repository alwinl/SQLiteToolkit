/*
 * unit_accesserror.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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

#include <string>

#include <gtest/gtest.h>

#include "sqliteaccess.h" // your class header

namespace
{
std::string expectedDetails( int status, const std::string &message )
{
	return "*** Error occurred: " + message + " (code: " + std::to_string( status ) + ")";
}
} // namespace

TEST( UnitAccessError, Constructor_should_set_fields )
{
	SQLiteAccessError err{ 42, "database is locked" };

	EXPECT_EQ( 42, err.code() );
	EXPECT_EQ( expectedDetails( 42, "database is locked" ), err.what() );
}

TEST( UnitAccessError, Details_with_different_inputs_should_format_correctly )
{
	SQLiteAccessError err1( 0, "ok" );
	EXPECT_EQ( expectedDetails( 0, "ok" ), err1.what() );

	SQLiteAccessError err2( -1, "failed" );
	EXPECT_EQ( expectedDetails( -1, "failed" ), err2.what() );

	SQLiteAccessError err3( 1234, "" );
	EXPECT_EQ( expectedDetails( 1234, "" ), err3.what() );
}

TEST( UnitAccessError, An_AccessError_can_be_thrown_and_caught )
{
	EXPECT_THROW( throw SQLiteAccessError( 7, "corrupt" ), SQLiteAccessError );
}

TEST( UnitAccessError, Details_should_be_preserved_when_caught )
{
	try {
		throw SQLiteAccessError( 7, "corrupt" );
	} catch( const SQLiteAccessError &e ) {
		EXPECT_EQ( 7, e.code() );
		EXPECT_EQ( expectedDetails( 7, "corrupt" ), e.what() );
		return;
	}

	FAIL() << "Expected SQLiteAccessError to be thrown";
}

class DerivedError : public SQLiteAccessError
{
public:
	DerivedError( int status_init, std::string msg_init ) : SQLiteAccessError( status_init, msg_init ) {}
};

TEST( UnitAccessError, A_derived_class_can_be_caught_polymorphically )
{
	SQLiteAccessError *dynamicErr = new DerivedError( 99, "base test" );
	EXPECT_NO_THROW( {
		try {
			throw *dynamicErr;
		} catch( const SQLiteAccessError &e ) {
			EXPECT_EQ( 99, e.code() );
			EXPECT_EQ( expectedDetails( 99, "base test" ), e.what() );
		}
	} );
	delete dynamicErr;
}