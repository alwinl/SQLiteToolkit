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
 */

#ifndef TEST_SQLITEACCESS_H
#define TEST_SQLITEACCESS_H

/**
    @file test_sqliteaccess.h Test the access classes

	Classes tested:
*/

#include <cppunit/TestFixture.h>
#include <cppunit/extensions/HelperMacros.h>

class DBConnection;

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 *
 */
class SQLStatementTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLStatementTest );

	CPPUNIT_TEST( ValidStringTest );

	CPPUNIT_TEST_SUITE_END();

	void ValidStringTest();
};

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 *
 */
class SQLiteConnectionTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteConnectionTest );

	// database construction posibilities
	CPPUNIT_TEST( ConstructValidNameTest );
	CPPUNIT_TEST( ConstructInvalidNameTest );
	CPPUNIT_TEST( ConstructEmptyNameTest );

	// Statement compilation possibilities
	CPPUNIT_TEST( CompileValidStatementTest );
	CPPUNIT_TEST( CompileInvalidStatementTest );
	CPPUNIT_TEST( CompileEmptyStatementTest );
//	CPPUNIT_TEST( CompileIncompleteStatementTest );
	CPPUNIT_TEST( CompileCommentOnlyStatementTest );

	//CPPUNIT_TEST( getLastOIDTest );	// this is tested in SQLiteStatementTest::PrepareAndRunTest

	CPPUNIT_TEST_SUITE_END();

	void ConstructValidNameTest();
	void ConstructEmptyNameTest();
	void ConstructInvalidNameTest();

	void CompileValidStatementTest();
	void CompileInvalidStatementTest();
	void CompileEmptyStatementTest();
	//void CompileIncompleteStatementTest();
	void CompileCommentOnlyStatementTest();


	//void getLastOIDTest();	// this is tested in SQLiteStatementTest::PrepareAndRunTest
public:
	void tearDown();

};

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 * Create a test database in the constructor and delete it in the destructor
 *
 * This
 */
class SQLiteCompiledStatementTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteCompiledStatementTest );

	CPPUNIT_TEST( ParameterTest );

	CPPUNIT_TEST_SUITE_END();

	void ParameterTest();

	DBConnection * conn;

public:
	void setUp();
	void tearDown();
};

#endif // TEST_SQLITEACCESS_H
