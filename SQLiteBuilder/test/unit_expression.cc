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

TEST( Expressions, can_be_default_constructed )
{
	EXPECT_EQ( std::string("true"), Expression().to_sql() );
}

TEST( Expressions, can_be_copy_constructed )
{
	EXPECT_EQ( std::string("CURRENT_TIME"), Expression(EXPR_TIME).to_sql() );	/* copy constructor */
}

TEST( Expressions, can_be_initialised_with_a_double )
{
	EXPECT_EQ( std::string("1.234000"), Expression(1.234).to_sql() );
}

TEST( Expressions, can_be_initialised_with_an_integer )
{
	EXPECT_EQ( std::string("1234"), Expression(1234).to_sql() );
}

TEST( Expressions, can_be_initialised_with_a_string )
{
	EXPECT_EQ( std::string("a std::string"), Expression(std::string("a std::string")).to_sql() );
}

TEST( Expressions, can_be_initialised_with_an_unsigned_long )
{
	EXPECT_EQ( std::string("1234"), Expression(1234UL).to_sql() );
}

TEST( Expressions, can_be_initialised_with_an_unsigned_short )
{
	unsigned short ustemp = 255;
	EXPECT_EQ( std::string("255"), Expression(ustemp).to_sql() );
}





TEST( Expressions, predefined_objects_are_encoded_correctly )
{
	EXPECT_EQ( std::string("true"), EXPR_TRUE.to_sql() );
	EXPECT_EQ( std::string("false"), EXPR_FALSE.to_sql() );
	EXPECT_EQ( std::string("NULL"), EXPR_NULL.to_sql() );
	EXPECT_EQ( std::string("CURRENT_TIME"), EXPR_TIME.to_sql() );
	EXPECT_EQ( std::string("CURRENT_DATE"), EXPR_DATE.to_sql() );
	EXPECT_EQ( std::string("CURRENT_TIMESTAMP"), EXPR_TIMESTAMP.to_sql() );
}

TEST( Expressions, can_be_assembled_from_expressions )
{
	EXPECT_EQ( std::string("(lastname) == (Doe)" ), Expression(  Expression("lastname") == Expression("Doe")).to_sql() );
	EXPECT_EQ( std::string("(lastname) != (Doe)" ), Expression(  Expression("lastname") != Expression("Doe")).to_sql() );
	EXPECT_EQ( std::string("! (lastname)"        ), Expression( !Expression("lastname")                     ).to_sql() );
	EXPECT_EQ( std::string("(lastname) and (Doe)"), Expression(  Expression("lastname") && Expression("Doe")).to_sql() );
	EXPECT_EQ( std::string("(lastname) or (Doe)" ), Expression(  Expression("lastname") || Expression("Doe")).to_sql() );
}

TEST( Expressions, can_be_chained_with_operators )
{
	EXPECT_EQ( std::string("(lastname) < (Doe)" ), Expression( Expression("lastname") <  Expression("Doe")).to_sql() );
	EXPECT_EQ( std::string("(lastname) <= (Doe)"), Expression( Expression("lastname") <= Expression("Doe")).to_sql() );
	EXPECT_EQ( std::string("Doe"),                 Expression( Expression("lastname") =  Expression("Doe")).to_sql() );
	EXPECT_EQ( std::string("(lastname) >= (Doe)"), Expression( Expression("lastname") >= Expression("Doe")).to_sql() );
	EXPECT_EQ( std::string("(lastname) > (Doe)"),  Expression( Expression("lastname") >  Expression("Doe")).to_sql() );
}

TEST( Expressions, can_be_combined )
{
	Expression condition_field( "lastname" );
	Expression condition_value( "Doe" );

	EXPECT_EQ( std::string("(lastname) == (Doe)"), Expression( condition_field == condition_value ).to_sql() );

	EXPECT_EQ( std::string("(firstname) == (Jane)"), Expression( Expression("firstname") == Expression("Jane") ).to_sql() );

	EXPECT_EQ( std::string( "isMale"), Expression( Expression("isMale") == EXPR_TRUE ).to_sql() );
	EXPECT_EQ( std::string( "! (isMale)"), Expression( Expression("isMale") == EXPR_FALSE ).to_sql() );
}
