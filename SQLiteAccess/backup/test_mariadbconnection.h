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

#ifndef TEST_MARIADBCONNECTION_H_INCLUDED
#define TEST_MARIADBCONNECTION_H_INCLUDED

#include <cppunit/TestFixture.h>
#include <cppunit/extensions/HelperMacros.h>

class DBConnection;

class MariaDBConnectionTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( MariaDBConnectionTest );

	// database construction possibilities
	CPPUNIT_TEST( ConnectToValidDBTest );
	CPPUNIT_TEST( ConnectToDBWithInvalidName );
	CPPUNIT_TEST( ConnectToDBWithNoName );
	CPPUNIT_TEST( ConnectUsingInvalidPassword );
	CPPUNIT_TEST( ConnectToWrongHost );
	CPPUNIT_TEST( ConnectToNonExistingDBTest );

	// Statement compilation possibilities
	CPPUNIT_TEST( CompileValidStatementTest );
	CPPUNIT_TEST( CompileInvalidStatementTest );
	CPPUNIT_TEST( CompileEmptyStatementTest );
	CPPUNIT_TEST( CompileIncompleteStatementTest );
	CPPUNIT_TEST( CompileCommentOnlyStatementTest );

	CPPUNIT_TEST_SUITE_END();

private:
	void ConnectToValidDBTest();
	void ConnectToDBWithNoName();
	void ConnectToDBWithInvalidName();
	void ConnectUsingInvalidPassword();
	void ConnectToWrongHost();
	void ConnectToNonExistingDBTest();

	void CompileValidStatementTest();
	void CompileInvalidStatementTest();
	void CompileEmptyStatementTest();
	void CompileIncompleteStatementTest();
	void CompileCommentOnlyStatementTest();

	DBConnection * make_access_test_connection();
};

#endif
