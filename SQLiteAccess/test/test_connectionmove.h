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

#ifndef CONNECTIONMOVETEST_H
#define CONNECTIONMOVETEST_H

#include <cppunit/TestFixture.h>
#include <cppunit/extensions/HelperMacros.h>

class ConnectionMoveTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( ConnectionMoveTest );

	CPPUNIT_TEST( test_copy_constructor );
	CPPUNIT_TEST( copies_should_point_to_the_same_pimpl_target );
	CPPUNIT_TEST( reassigning_to_different_connection_should_update_pimpl );
	CPPUNIT_TEST( multiple_prepared_statements );

	CPPUNIT_TEST_SUITE_END();

private:
    void test_copy_constructor();

    void copies_should_point_to_the_same_pimpl_target();
    void reassigning_to_different_connection_should_update_pimpl();

    void multiple_prepared_statements();
};

#endif // CONNECTIONMOVETEST_H
