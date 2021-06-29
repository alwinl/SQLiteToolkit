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

#ifndef TEST_MARIADBACCESS_H
#define TEST_MARIADBACCESS_H

#include <cppunit/TestFixture.h>
#include <cppunit/extensions/HelperMacros.h>


class MariaDBAccessTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( MariaDBAccessTest );

	CPPUNIT_TEST( ConstructorTest );
	CPPUNIT_TEST( JamboAccess );
	CPPUNIT_TEST( InvalidPasswdTest );

	CPPUNIT_TEST_SUITE_END();

	void ConstructorTest();
	void JamboAccess();
	void InvalidPasswdTest();
};

#endif // TEST_MARIADBACCESS_H
