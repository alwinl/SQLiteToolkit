/*
 * unit_createtable.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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

#include "../src/SQLiteBuilder.h"

TEST( CreateTableStatements, without_a_table_name_will_throw )
{
	EXPECT_THROW( CreateTableStatement(""), StatementError );
}

TEST( CreateTableStatements, without_columns_or_select_will_throw )
{
	EXPECT_THROW( CreateTableStatement("persons").get_sql(), StatementError );
}

TEST( CreateTableStatements, can_be_constructed_with_a_name )
{
	EXPECT_NO_THROW( CreateTableStatement("persons") );
}

TEST( CreateTableStatements, with_table_name_and_column_will_produce_sql )
{
	CreateTableStatement statement( "persons" );

	statement.addColumn( "lastname", "text" );

	EXPECT_EQ( statement.get_sql(), "create table persons( lastname text );" );
}

TEST( CreateTableStatements, with_multiple_columns_will_produce_sql )
{
	CreateTableStatement statement( "persons" );

	statement.addColumn( "firstname", "text" );
	statement.addColumn( "lastname", "text" );
	statement.addColumn( "age", "int" );
	statement.addColumn( "height", "double" );

	EXPECT_EQ( statement.get_sql(), "create table persons( firstname text, lastname text, age int, height double );" );
}

TEST( CreateTableStatements, with_a_column_with_fieldsize_will_produce_sql )
{
	CreateTableStatement statement( "persons" );

	statement.addColumn( "lastname", "text", 5 );

	EXPECT_EQ( statement.get_sql(), "create table persons( lastname text(5) );" );
}

