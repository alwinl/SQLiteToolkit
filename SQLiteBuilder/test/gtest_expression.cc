/*
 * gtest_expression.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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

#include <gtest/gtest.h>

#include "SQLiteBuilder.h"

TEST( SQLiteExpressionConstructorTests,  DefaultConstruction )
{
	EXPECT_EQ( std::string("true"), std::string(Expression()) );
}

TEST( SQLiteExpressionConstructorTests,  CopyConstruction )
{
	EXPECT_EQ( std::string("CURRENT_TIME"), std::string(Expression(EXPR_TIME)) );	/* copy constructor */
}

TEST( SQLiteExpressionConstructorTests,  DoubleConstruction )
{
	EXPECT_EQ( std::string("1.234000"), std::string(Expression(1.234)) );
}

TEST( SQLiteExpressionConstructorTests,  IntegerConstruction )
{
	EXPECT_EQ( std::string("1234"), std::string(Expression(1234)) );
}

TEST( SQLiteExpressionConstructorTests,  stringConstruction )
{
	EXPECT_EQ( std::string("a std::string"), std::string(Expression(std::string("a std::string"))) );
}

TEST( SQLiteExpressionConstructorTests,  ULongConstruction )
{
	EXPECT_EQ( std::string("1234"), std::string(Expression(1234UL)) );
}

TEST( SQLiteExpressionConstructorTests,  UShortConstruction )
{
	unsigned short ustemp = 255;
	EXPECT_EQ( std::string("255"), std::string(Expression(ustemp)) );
}





TEST( SQLiteExpressionTest, PredefinedObjectsTests )
{
	EXPECT_EQ( std::string("true"), std::string( EXPR_TRUE ) );
	EXPECT_EQ( std::string("false"), std::string( EXPR_FALSE ) );
	EXPECT_EQ( std::string("NULL"), std::string( EXPR_NULL ) );
	EXPECT_EQ( std::string("CURRENT_TIME"), std::string( EXPR_TIME ) );
	EXPECT_EQ( std::string("CURRENT_DATE"), std::string( EXPR_DATE ) );
	EXPECT_EQ( std::string("CURRENT_TIMESTAMP"), std::string( EXPR_TIMESTAMP ) );
}

TEST( SQLiteExpressionTest, LogicalOperatorTests )
{
	EXPECT_EQ( std::string("(lastname) == (Doe)" ), std::string( Expression(  Expression("lastname") == Expression("Doe"))) );
	EXPECT_EQ( std::string("(lastname) != (Doe)" ), std::string( Expression(  Expression("lastname") != Expression("Doe"))) );
	EXPECT_EQ( std::string("! (lastname)"        ), std::string( Expression( !Expression("lastname")                     )) );
	EXPECT_EQ( std::string("(lastname) and (Doe)"), std::string( Expression(  Expression("lastname") && Expression("Doe"))) );
	EXPECT_EQ( std::string("(lastname) or (Doe)" ), std::string( Expression(  Expression("lastname") || Expression("Doe"))) );
}

TEST( SQLiteExpressionTest, NumericOperatorTests )
{
	EXPECT_EQ( std::string("(lastname) < (Doe)" ), std::string( Expression( Expression("lastname") <  Expression("Doe"))) );
	EXPECT_EQ( std::string("(lastname) <= (Doe)"), std::string( Expression( Expression("lastname") <= Expression("Doe"))) );
	EXPECT_EQ( std::string("Doe"),                 std::string( Expression( Expression("lastname") =  Expression("Doe"))) );
	EXPECT_EQ( std::string("(lastname) >= (Doe)"), std::string( Expression( Expression("lastname") >= Expression("Doe"))) );
	EXPECT_EQ( std::string("(lastname) > (Doe)"),  std::string( Expression( Expression("lastname") >  Expression("Doe"))) );
}

TEST( SQLiteExpressionTest, CombinatorialTest )
{
	Expression condition_field( "lastname" );
	Expression condition_value( "Doe" );

	EXPECT_EQ( std::string("(lastname) == (Doe)"), std::string(Expression( condition_field == condition_value )) );

	EXPECT_EQ( std::string("(firstname) == (Jane)"), std::string(Expression( Expression("firstname") == Expression("Jane") )) );

	EXPECT_EQ( std::string( "isMale"), std::string( Expression( Expression("isMale") == EXPR_TRUE )) );
	EXPECT_EQ( std::string( "! (isMale)"), std::string( Expression( Expression("isMale") == EXPR_FALSE )) );
}
