/*
 * Copyright 2022 Alwin Leerling <dna.leerling@gmail.com>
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

#ifndef TEST_COMPILATION_H
#define TEST_COMPILATION_H

#include <cppunit/TestFixture.h>
#include <cppunit/extensions/HelperMacros.h>

class SQLiteConnection;

class CompilationTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( CompilationTest );

    CPPUNIT_TEST( valid_statement_should_compile );
    CPPUNIT_TEST( invalid_statement_should_fail );
    CPPUNIT_TEST( empty_statement_should_fail );
    CPPUNIT_TEST( comment_only_statement_should_fail );

	CPPUNIT_TEST_SUITE_END();

public:
    void setUp();
    void tearDown();

private:
	SQLiteConnection * conn;

	void valid_statement_should_compile();
	void invalid_statement_should_fail();
	void empty_statement_should_fail();
	void comment_only_statement_should_fail();
};

#endif // TEST_COMPILATION_H
