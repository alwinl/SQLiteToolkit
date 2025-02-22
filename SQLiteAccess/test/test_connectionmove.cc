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

#include "test_connectionmove.h"

#include "sqliteaccess.h"

#include <string>
#include <algorithm>
#include <iterator>
#include <iostream>
#include <ostream>

CPPUNIT_TEST_SUITE_REGISTRATION( ConnectionMoveTest );

void ConnectionMoveTest::test_copy_constructor()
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
		SQLiteStatementString insert_sql("insert into persons (firstname, lastname) values ('John', 'Doe' )");
		SQLiteCompiledStatement * insert_statement = original_connection.compile( temp );
		int result = insert_statement->step();
		CPPUNIT_ASSERT_EQUAL_MESSAGE( "inserting record failed", 1, result );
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


			CPPUNIT_ASSERT_EQUAL_MESSAGE( "firstname different", std::string("John"), firstname );
			CPPUNIT_ASSERT_EQUAL_MESSAGE( "Lastname different", std::string("Doe"), lastname );
			CPPUNIT_ASSERT_EQUAL_MESSAGE( "Height different", height, 1.82 );
			CPPUNIT_ASSERT_EQUAL_MESSAGE( "Age different", age, 44 );
			//CPPUNIT_ASSERT_EQUAL( 0, std::memcmp( picture, {0x01, 0x02, 0x03, 0x04}, 4) );


			++i;
		}

		CPPUNIT_ASSERT_EQUAL_MESSAGE( "Not the right amount of records", (unsigned int)1, i );

		remove( "connectionmove_test.db" );

	}
	catch( SQLiteAccessError& e ) {
		CPPUNIT_FAIL( e.details() );
	}
}

void ConnectionMoveTest::copies_should_point_to_the_same_pimpl_target()
{
	SQLiteConnection connection( "pimpl_test.db" );
	SQLiteConnection second( connection );

	CPPUNIT_ASSERT_MESSAGE( "Connection objects are the same", &connection != &second );
	CPPUNIT_ASSERT_MESSAGE( "Pimpls are not equal", connection.equal_pimple( second ) );

	connection.disconnect();
	remove( "pimpl_test.db" );
}

void ConnectionMoveTest::reassigning_to_different_connection_should_update_pimpl()
{
	SQLiteConnection first( "pimpl_test.db" );
	SQLiteConnection second( first );

	CPPUNIT_ASSERT_MESSAGE( "First and second pimpls are NOT the same", first.equal_pimple( second) );

	SQLiteConnection third( "another.db" );

	second = third;

	CPPUNIT_ASSERT_MESSAGE( "First and second pimpls are the SAME", !first.equal_pimple( second) );
	CPPUNIT_ASSERT_MESSAGE( "Third and second pimpls are NOT the same", third.equal_pimple( second) );

	first.disconnect();
	third.disconnect();

	remove( "pimpl_test.db" );
	remove( "another.db" );
}

void ConnectionMoveTest::multiple_prepared_statements()
{
	try {
		SQLiteConnection first( "prep_statement.db" );

		SQLiteStatementString temp("create table if not exists persons ( firstname text, lastname text, age integer, height double )");
		SQLiteCompiledStatement * table_creation = first.compile( temp );

		CPPUNIT_ASSERT_MESSAGE( "Table creation", table_creation->step() == 0);
		delete table_creation;

		SQLiteStatementString insert_sql("insert into persons ( firstname, lastname, age, height) values ( \'John\', \'Doe\', \"44\", \"1.82\" )");
		SQLiteCompiledStatement * insert_statement = first.compile( insert_sql );

		SQLiteStatementString select_sql("select * from persons");
		SQLiteCompiledStatement * select_statement = first.compile( select_sql );

		CPPUNIT_ASSERT_MESSAGE( "Inserting", insert_statement->step() == 1 );

		select_statement->step();

	}
	catch( SQLiteAccessError& e ) {
		CPPUNIT_FAIL( e.details() );
	}

	remove( "prep_statement.db" );
}