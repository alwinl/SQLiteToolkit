/*
 * gtest_connectionmove.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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

#include <string>
#include <algorithm>
#include <iterator>
#include <iostream>
#include <ostream>

TEST( ConnectionMoveTest,  test_copy_constructor)
{
	try {
		SQLiteConnection original_connection( "connectionmove_test.db" );
		//SQLiteConnection new_copy( original_connection );
		//SQLiteConnection select_copy( original_connection );

		//SQLiteStatementString temp("create table if not exists persons (firstname text, lastname text, age integer, height double )");
		SQLiteStatementString temp("create table if not exists persons (firstname text, lastname text )");
		SQLiteCompiledStatement * table_creation = original_connection.compile( temp );
		table_creation->step();
		delete table_creation;

		SQLiteStatementString check("SELECT name FROM sqlite_master WHERE type='table' AND name='persons'");

		SQLiteCompiledStatement * table_check = original_connection.compile( check );

		std::vector<std::string> names = table_check->column_names();
		std::copy( names.begin(), names.end(), std::ostream_iterator<std::string>(std::cout, " ") );
		table_check->step();
		std::string output;
		table_check->read( "name", output );

		std::cout << output;

		SQLiteStatementString check2("PRAGMA table_info(persons)");

		SQLiteCompiledStatement * table_check2 = original_connection.compile( check2 );
		std::vector<std::string> names2 = table_check2->column_names();
		std::copy( names2.begin(), names2.end(), std::ostream_iterator<std::string>(std::cout, " ") );

		while( table_check2->step() ) {

		}



		//SQLiteStatementString insert_sql("insert into persons (firstname, lastname, age, height) values (\"John\", \"Doe\", 44, 1.82 )");
		SQLiteStatementString insert_sql("insert into persons (firstname, lastname) values (\'John\', \'Doe\' )");
		SQLiteCompiledStatement * insert_statement = original_connection.compile( temp );
		int result = insert_statement->step();
		ASSERT_EQ( 1, result ) << "inserting record failed";
		delete insert_statement;

		SQLiteStatementString select_sql("select * from persons");
		SQLiteCompiledStatement * select_statement = original_connection.compile( temp );


		unsigned int i = 0;
		while( select_statement->step() ) {

			std::string firstname;
			std::string lastname;
			int age;
			double height;
			//char picture[4];

			select_statement->read( "firstname", firstname );
			select_statement->read( "lastname", lastname );
			select_statement->read( "age", &age );
			select_statement->read( "height", &height );
			//select_statement->read( "picture", picture, 4 );


			EXPECT_EQ( std::string("John"), firstname ) << "firstname different";
			EXPECT_EQ( std::string("Doe"), lastname ) << "Lastname different";
			EXPECT_EQ( height, 1.82 ) << "Height different";
			EXPECT_EQ( age, 44 ) << "Age different";
			//CPPUNIT_ASSERT_EQUAL( 0, std::memcmp( picture, {0x01, 0x02, 0x03, 0x04}, 4) );


			++i;
		}

		EXPECT_EQ( (unsigned int)1, i ) << "Not the right amount of records";

		remove( "connectionmove_test.db" );

	}
	catch( SQLiteAccessError& e ) {
		FAIL() << e.details();
	}
}

TEST( ConnectionMoveTest,  copies_should_point_to_the_same_pimpl_target )
{
	SQLiteConnection connection( "pimpl_test.db" );
	SQLiteConnection second( connection );

	EXPECT_TRUE( &connection != &second ) << "Connection objects are the same";
	EXPECT_TRUE( connection.equal_pimple( second ) ) << "Pimpls are not equal";

	connection.disconnect();
	remove( "pimpl_test.db" );
}

TEST( ConnectionMoveTest,  reassigning_to_different_connection_should_update_pimpl )
{
	SQLiteConnection first( "pimpl_test.db" );
	SQLiteConnection second( first );

	EXPECT_TRUE( first.equal_pimple( second) ) << "First and second pimpls are NOT the same";

	SQLiteConnection third( "another.db" );

	second = third;

	EXPECT_TRUE( !first.equal_pimple( second) ) << "First and second pimpls are the SAME";     
	EXPECT_TRUE( third.equal_pimple( second) ) << "Third and second pimpls are NOT the same";

	first.disconnect();
	third.disconnect();

	remove( "pimpl_test.db" );
	remove( "another.db" );
}

TEST( ConnectionMoveTest,  multiple_prepared_statements )
{
	try {
		SQLiteConnection first( "prep_statement.db" );

		SQLiteStatementString temp("create table if not exists persons ( firstname text, lastname text, age integer, height double )");
		SQLiteCompiledStatement * table_creation = first.compile( temp );

		EXPECT_EQ( 0, table_creation->step() ) << "Table creation";
		delete table_creation;

		SQLiteStatementString insert_sql("insert into persons ( firstname, lastname, age, height) values ( \'John\', \'Doe\', \"44\", \"1.82\" )");
		SQLiteCompiledStatement * insert_statement = first.compile( insert_sql );

		SQLiteStatementString select_sql("select * from persons");
		SQLiteCompiledStatement * select_statement = first.compile( select_sql );

		EXPECT_EQ( 1, insert_statement->step() ) << "Inserting";

		select_statement->step();

	}
	catch( SQLiteAccessError& e ) {
		FAIL() << e.details();
	}

	remove( "prep_statement.db" );
}