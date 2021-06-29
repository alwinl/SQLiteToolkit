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

#ifndef TEST_SQLITEDATASET_H
#define TEST_SQLITEDATASET_H

/**
    @file test_sqlitedataset.h Test the  classes

	Classes tested:
*/

#include <cppunit/TestFixture.h>
#include <cppunit/extensions/HelperMacros.h>

class SQLiteConnection;

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 *	I guess the first thing to check if this object can do CRUD operations
 */
class SQLiteDataSetTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteDataSetTest );

	CPPUNIT_TEST( InsertOperation );

	CPPUNIT_TEST_SUITE_END();

	void InsertOperation();


public:
	void setUp();
	void tearDown();

private:
	SQLiteConnection * conn;
};

#endif // TEST_SQLITEDATASET_H
