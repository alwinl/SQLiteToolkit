/*
 * unit_connection.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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

#include <type_traits>

#include "sqliteaccess.h"

static_assert(!std::is_copy_constructible_v<SQLiteConnection>);
static_assert(!std::is_copy_assignable_v<SQLiteConnection>);
static_assert(std::is_move_constructible_v<SQLiteConnection>);
static_assert(std::is_move_assignable_v<SQLiteConnection>);

TEST( UnitSQLiteConnection, valid_name_construction_should_succeed )
{
	EXPECT_NO_THROW ( SQLiteConnection ValidName( ":memory:" ) );
}

TEST( UnitSQLiteConnection, invalid_name_construction_should_fail )
{
	EXPECT_THROW( SQLiteConnection InvalidDBName( "/" ), SQLiteAccessError );
}

TEST( UnitSQLiteConnection, construction_without_name_should_fail )
{
	EXPECT_THROW( SQLiteConnection EmptyDBName( "" ), SQLiteAccessError );
}

TEST( IntSQLiteConnection, can_insert_and_query )
{
	SQLiteConnection connection( ":memory:" );

	SQLiteStatementString create( "CREATE TABLE example (id INTEGER);" );
	EXPECT_EQ( SQLiteCompiledStatement::StepResult::ACTION_STATEMENT, connection.compile( create.get_statement() ).step() );

	SQLiteStatementString insert( "INSERT INTO example VALUES (42);" );
	EXPECT_EQ( SQLiteCompiledStatement::StepResult::ACTION_STATEMENT, connection.compile( insert.get_statement() ).step() );

	SQLiteStatementString query( "SELECT id FROM example;" );
	auto &statement = connection.compile( query.get_statement() );

	EXPECT_EQ( SQLiteCompiledStatement::StepResult::VALID_RECORD, statement.step() );

	int id = 0;
	statement.read( "id", &id );

	EXPECT_EQ( id, 42 );
}

TEST( IntSQLiteConnection, can_have_multiple_prepared_statements )
{
	SQLiteStatementString create_person_table(
		"create table if not exists persons ( firstname text, lastname text, age integer, height double );" );
	SQLiteStatementString insert_person(
		"insert into persons ( firstname, lastname, age, height) values ( \'John\', \'Doe\', \"44\", \"1.82\" );" );
	SQLiteStatementString select_all_persons( "select * from persons;" );

	SQLiteConnection db( ":memory:" );

	{
		SQLiteCompiledStatement &table_creation = db.compile( create_person_table.get_statement() );
		EXPECT_EQ( SQLiteCompiledStatement::StepResult::ACTION_STATEMENT, table_creation.step() ) << "Table creation";
		db.release( table_creation );
	}

	SQLiteCompiledStatement &select_statement = db.compile( select_all_persons.get_statement() );
	SQLiteCompiledStatement &insert_statement = db.compile( insert_person.get_statement() );

	EXPECT_EQ( SQLiteCompiledStatement::StepResult::ACTION_STATEMENT, insert_statement.step() ) << "Inserting";
	EXPECT_EQ( 1, insert_statement.get_affected_records() );
	ASSERT_EQ( SQLiteCompiledStatement::StepResult::VALID_RECORD, select_statement.step() ) << "Selecting";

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
	EXPECT_EQ( age, 44 ) << "Age different";
	EXPECT_DOUBLE_EQ( height, 1.82 ) << "Height different";
}

TEST( IntSQLiteConnection, can_have_named_parameters )
{
	SQLiteConnection db( ":memory:" );

	{
		SQLiteStatementString create_person_table(
			"create table if not exists persons ( firstname text, lastname text, age integer, height double );" );

		SQLiteCompiledStatement &table_creation = db.compile( create_person_table.get_statement() );
		EXPECT_EQ( SQLiteCompiledStatement::StepResult::ACTION_STATEMENT, table_creation.step() ) << "Table creation";
		db.release( table_creation );
	}

	{
		SQLiteStatementString insert_person(
			"insert into persons ( firstname, lastname, age, height) values ( :first, :last, :age, :height );" );

		SQLiteCompiledStatement &insert_statement = db.compile( insert_person.get_statement() );

		insert_statement.set_parameter( ":first", "John" );
		insert_statement.set_parameter( ":last", "Doe" );
		insert_statement.set_parameter( ":age", 44 );
		insert_statement.set_parameter( ":height", 1.82 );

		EXPECT_THROW( insert_statement.set_parameter( ":missing", 42 ), std::out_of_range );

		EXPECT_EQ( SQLiteCompiledStatement::StepResult::ACTION_STATEMENT, insert_statement.step() ) << "Inserting";

		db.release( insert_statement );
	}

	{
		SQLiteStatementString select_all_persons( "select * from persons;" );

		SQLiteCompiledStatement &select_statement = db.compile( select_all_persons.get_statement() );
		ASSERT_EQ( SQLiteCompiledStatement::StepResult::VALID_RECORD, select_statement.step() ) << "Selecting";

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
		EXPECT_EQ( age, 44 ) << "Age different";
		EXPECT_DOUBLE_EQ( height, 1.82 ) << "Height different";

		db.release( select_statement );
	}
}