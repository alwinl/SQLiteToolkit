/*
 * Copyright 2017 Alwin Leerling <dna.leerling@gmail.com>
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

#ifndef TEST_SQLITEEXPRESSION_H
#define TEST_SQLITEEXPRESSION_H

/**
    @file test_sqliteexpression.h Test the  classes

	Classes tested:
*/

#include <cppunit/TestFixture.h>
#include <cppunit/extensions/HelperMacros.h>

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 *
 */
class SQLiteExpressionConstructorTests : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteExpressionConstructorTests );

	CPPUNIT_TEST( DefaultConstruction );
	CPPUNIT_TEST( CopyConstruction );
	CPPUNIT_TEST( DoubleConstruction );
	CPPUNIT_TEST( IntegerConstruction );
	CPPUNIT_TEST( StringConstruction );
	CPPUNIT_TEST( ULongConstruction );
	CPPUNIT_TEST( UShortConstruction );

	CPPUNIT_TEST_SUITE_END();

	void DefaultConstruction();
	void CopyConstruction();
	void DoubleConstruction();
	void IntegerConstruction();
	void StringConstruction();
	void ULongConstruction();
	void UShortConstruction();
};

class SQLiteExpressionTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteExpressionTest );

	CPPUNIT_TEST( PredefinedObjectsTests );
	CPPUNIT_TEST( LogicalOperatorTests );
	CPPUNIT_TEST( NumericOperatorTests );
	CPPUNIT_TEST( CombinatorialTest );

	CPPUNIT_TEST_SUITE_END();

	void PredefinedObjectsTests();
	void LogicalOperatorTests();
	void NumericOperatorTests();
	void CombinatorialTest();
};

#endif // TEST_SQLITEEXPRESSION_H
