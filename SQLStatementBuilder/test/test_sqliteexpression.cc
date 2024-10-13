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

/**
    @file test_sqliteexpression.cpp Test the  classes

	Classes tested:
		Expression
 **/

#include "test_sqliteexpression.h"

CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteExpressionConstructorTests );
CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteExpressionTest );

#include "../src/SQLStatementBuilder.h"

using namespace std;

void SQLiteExpressionConstructorTests::DefaultConstruction()
{
	CPPUNIT_ASSERT_EQUAL( string("true"), string(Expression()) );
}

void SQLiteExpressionConstructorTests::CopyConstruction()
{
	CPPUNIT_ASSERT_EQUAL( string("CURRENT_TIME"), string(Expression(EXPR_TIME)) );	/* copy constructor */
}

void SQLiteExpressionConstructorTests::DoubleConstruction()
{
	CPPUNIT_ASSERT_EQUAL( string("1.234000"), string(Expression(1.234)) );
}

void SQLiteExpressionConstructorTests::IntegerConstruction()
{
	CPPUNIT_ASSERT_EQUAL( string("1234"), string(Expression(1234)) );
}

void SQLiteExpressionConstructorTests::StringConstruction()
{
	CPPUNIT_ASSERT_EQUAL( string("a string"), string(Expression(string("a string"))) );
}

void SQLiteExpressionConstructorTests::ULongConstruction()
{
	CPPUNIT_ASSERT_EQUAL( string("1234"), string(Expression(1234UL)) );
}

void SQLiteExpressionConstructorTests::UShortConstruction()
{
	unsigned short ustemp = 255;
	CPPUNIT_ASSERT_EQUAL( string("255"), string(Expression(ustemp)) );
}





void SQLiteExpressionTest::PredefinedObjectsTests()
{
	CPPUNIT_ASSERT_EQUAL( string("true"), string( EXPR_TRUE ) );
	CPPUNIT_ASSERT_EQUAL( string("false"), string( EXPR_FALSE ) );
	CPPUNIT_ASSERT_EQUAL( string("NULL"), string( EXPR_NULL ) );
	CPPUNIT_ASSERT_EQUAL( string("CURRENT_TIME"), string( EXPR_TIME ) );
	CPPUNIT_ASSERT_EQUAL( string("CURRENT_DATE"), string( EXPR_DATE ) );
	CPPUNIT_ASSERT_EQUAL( string("CURRENT_TIMESTAMP"), string( EXPR_TIMESTAMP ) );
}

void SQLiteExpressionTest::LogicalOperatorTests()
{
	CPPUNIT_ASSERT_EQUAL( string("(lastname) == (Doe)" ), string( Expression(  Expression("lastname") == Expression("Doe"))) );
	CPPUNIT_ASSERT_EQUAL( string("(lastname) != (Doe)" ), string( Expression(  Expression("lastname") != Expression("Doe"))) );
	CPPUNIT_ASSERT_EQUAL( string("! (lastname)"        ), string( Expression( !Expression("lastname")                     )) );
	CPPUNIT_ASSERT_EQUAL( string("(lastname) and (Doe)"), string( Expression(  Expression("lastname") && Expression("Doe"))) );
	CPPUNIT_ASSERT_EQUAL( string("(lastname) or (Doe)" ), string( Expression(  Expression("lastname") || Expression("Doe"))) );
}

void SQLiteExpressionTest::NumericOperatorTests()
{
	CPPUNIT_ASSERT_EQUAL( string("(lastname) < (Doe)" ), string( Expression( Expression("lastname") <  Expression("Doe"))) );
	CPPUNIT_ASSERT_EQUAL( string("(lastname) <= (Doe)"), string( Expression( Expression("lastname") <= Expression("Doe"))) );
	CPPUNIT_ASSERT_EQUAL( string("Doe"),                 string( Expression( Expression("lastname") =  Expression("Doe"))) );
	CPPUNIT_ASSERT_EQUAL( string("(lastname) >= (Doe)"), string( Expression( Expression("lastname") >= Expression("Doe"))) );
	CPPUNIT_ASSERT_EQUAL( string("(lastname) > (Doe)"),  string( Expression( Expression("lastname") >  Expression("Doe"))) );
}

void SQLiteExpressionTest::CombinatorialTest()
{
	Expression condition_field( "lastname" );
	Expression condition_value( "Doe" );

	CPPUNIT_ASSERT_EQUAL( string("(lastname) == (Doe)"), string(Expression( condition_field == condition_value )) );

	CPPUNIT_ASSERT_EQUAL( string("(firstname) == (Jane)"), string(Expression( Expression("firstname") == Expression("Jane") )) );

	CPPUNIT_ASSERT_EQUAL( string( "isMale"), string( Expression( Expression("isMale") == EXPR_TRUE )) );
	CPPUNIT_ASSERT_EQUAL( string( "! (isMale)"), string( Expression( Expression("isMale") == EXPR_FALSE )) );
}
