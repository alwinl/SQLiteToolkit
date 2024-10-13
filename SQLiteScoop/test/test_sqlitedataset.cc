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
 */

/**
    @file test_sqlitedataset.cpp

	Classes tested:
		SQLiteDataSet
 **/

#include <sstream>

#include "test_sqlitedataset.h"

#include "sqliteaccess.h"
#include "../src/sqlitedataset.h"
#include "../src/sqliteresolver.h"

CPPUNIT_TEST_SUITE_REGISTRATION( SQLiteDataSetTest );

class PersonSet : public SQLiteDataSet
{
public:
	PersonSet( SQLiteConnection a_conn ) : SQLiteDataSet( a_conn, "persons" ),
							IM_firstname( "firstname", &firstname),	IM_lastname( "lastname", &lastname ), IM_age( "age", &age )
	{
		add_resolver( &IM_firstname );
		add_resolver( &IM_lastname );
		add_resolver( &IM_age );
	};

	virtual ~PersonSet() {};


	void set_person( std::string a_firstname, std::string a_lastname, int an_age )
	{
		firstname = a_firstname;
		lastname = a_lastname;
		age = an_age;
	}

	void get_person( std::string& a_firstname, std::string& a_lastname, int& an_age )
	{
		a_firstname = firstname;
		a_lastname = lastname;
		an_age = age;
	}

	void display( std::ostream& os )
	{
		os << "I am " << firstname << " " << lastname << " and am " << age << " years old" << std::endl;
	}

private:
	std::string firstname;
	std::string lastname;
	int age;

    virtual void process_record() {
		std::stringstream sos;
		display( sos );
		CPPUNIT_ASSERT_EQUAL( std::string("I am John Doe and am 36 years old\n"), sos.str() );	// record_create should create one record

    };


	SQLiteStringResolver IM_firstname;
	SQLiteStringResolver IM_lastname;
	SQLiteIntResolver IM_age;
};

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 *  To test the dataset class we need to create a test database
 *  with a table.
 */
void SQLiteDataSetTest::setUp()
{
	try {
        conn = new SQLiteConnection( "test_dataset.db" );
		PersonSet people( *conn );
        people.create_table();

	}
	catch( SQLiteAccessError& e ) {
		CPPUNIT_FAIL( e.details() );
	}
	catch( ... ) {
		CPPUNIT_FAIL( "Unknown exception thrown." );
	}
}

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 * Clean up the mess we made
 */
void SQLiteDataSetTest::tearDown()
{
	delete conn;
	remove("test_dataset.db");
}

/**------------------------------------------------------------------------------------------------
 * \brief
 */
void SQLiteDataSetTest::InsertOperation()
{
	PersonSet people( *conn );

	// lets try to insert a person:
	people.set_person( "\"John\"", "\"Doe\"", 36 );

	CPPUNIT_ASSERT_EQUAL( 1, people.record_create() );	// record_create should create one record

	people.select_records();
}
