/*
 * int_compilation.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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

#include "sqliteaccess.h"

TEST( IntCompilation, Valid_statement_should_compile )
{
	SQLiteConnection conn( ":memory:" );
	SQLiteStatementString valid_sql( "create table if not exists person(name text, lastname text, age integer);" );

	EXPECT_NO_THROW( conn.compile( valid_sql.get_statement() ) );
}

TEST( IntCompilation, Invalid_statement_should_fail )
{
	SQLiteConnection conn( ":memory:" );
	SQLiteStatementString invalid_sql( "this is wrong" );

	EXPECT_THROW( conn.compile( invalid_sql.get_statement() ), SQLiteAccessError );
}

TEST( IntCompilation, Empty_statement_should_fail )
{
	SQLiteConnection conn( ":memory:" );
	SQLiteStatementString empty_sql( "" );

	// SQLite does not regard an empty statement as an error, but our toolkit throws an exception
	EXPECT_THROW( conn.compile( empty_sql.get_statement() ), SQLiteAccessError );
}

TEST( IntCompilation, Comment_only_statement_should_fail )
{
	SQLiteConnection conn( ":memory:" );
	SQLiteStatementString comment_only_sql( "/* this is a comment only statement*/" );

	EXPECT_THROW( conn.compile( comment_only_sql.get_statement() ), SQLiteAccessError );
}

/*
 Incomplete statements are still unclear. If a statement is only missing a semi-colon sqlite parses the string without
 errors If the statement is only half there ( say "create table if no" it throws a syntax error Should test at a later
 stage is a missing semi-colon results in executable byte code or not
*/
TEST( IntCompilation, Incomplete_statement_should_fail )
{
	SQLiteConnection conn( ":memory:" );
	SQLiteStatementString incomplete_sql( "create table if not exists person(name text, lastname" );

	EXPECT_THROW( conn.compile( incomplete_sql.get_statement() ), SQLiteAccessError );
}

TEST( IntCompilation, test_copy_constructor )
{
	SQLiteConnection connection( ":memory:" );

	SQLiteStatementString table_creation_sql(
		"create table if not exists persons (firstname text, lastname text, age integer, height double );" );

	EXPECT_EQ( SQLiteCompiledStatement::StepResult::ACTION_STATEMENT, connection.compile( table_creation_sql.get_statement() ).step() ) << "Table creation";

	SQLiteStatementString check( "SELECT name FROM sqlite_master WHERE type='table' AND name='persons';" );

	SQLiteCompiledStatement &table_check = connection.compile( check.get_statement() );

	std::vector<std::string> actual = table_check.get_column_names();
	std::vector<std::string> expected { "name" };

	EXPECT_EQ( actual.size(), expected.size() );
	for( size_t idx = 0; idx < actual.size(); ++idx )
		EXPECT_EQ( actual[idx], expected[idx] );

	table_check.step();

	std::string output;
	table_check.read( "name", output );

	EXPECT_EQ( output, "persons" );

	SQLiteStatementString insert_sql(
		"insert into persons (firstname, lastname, age, height) values (\"John\", \"Doe\", 44, 1.82 );" );

	ASSERT_EQ( SQLiteCompiledStatement::StepResult::ACTION_STATEMENT, connection.compile( insert_sql.get_statement() ).step() ) << "inserting record failed";

	SQLiteStatementString select_sql( "select * from persons;" );
	SQLiteCompiledStatement &select_statement = connection.compile( select_sql.get_statement() );

	unsigned int i = 0;
	while( select_statement.step() == SQLiteCompiledStatement::StepResult::VALID_RECORD ) {

		std::string firstname;
		std::string lastname;
		int age;
		double height;

		select_statement.read( "firstname", firstname );
		select_statement.read( "lastname", lastname );
		select_statement.read( "age", &age );
		select_statement.read( "height", &height );

		EXPECT_EQ( std::string( "John" ), firstname ) << "firstname different";
		EXPECT_EQ( std::string( "Doe" ), lastname ) << "Lastname different";
		EXPECT_EQ( height, 1.82 ) << "Height different";
		EXPECT_EQ( age, 44 ) << "Age different";

		++i;
	}

	EXPECT_EQ( (unsigned int)1, i ) << "Not the right amount of records";
}

