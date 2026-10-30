/*
 * gtest_dataset.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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
#include "sqlitedataset.h"
#include "sqliteresolver.h"


class PersonSet : public SQLiteDataSet
{
public:
	PersonSet( SQLiteConnection& a_conn ) : SQLiteDataSet( a_conn, "persons" ),
							IM_firstname( "firstname", &firstname),	IM_lastname( "lastname", &lastname ), IM_age( "age", &age )
	{
		add_resolver( &IM_firstname );
		add_resolver( &IM_lastname );
		add_resolver( &IM_age );

		create_table();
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
		EXPECT_EQ( std::string("I am John Doe and am 36 years old\n"), sos.str() );	// create_record should create one record

    };

	SQLiteStringResolver IM_firstname;
	SQLiteStringResolver IM_lastname;
	SQLiteIntResolver IM_age;
};

TEST( UnitSQLiteDataSet, InsertOperation )
{
    SQLiteConnection conn(":memory:");

	PersonSet people( conn );

	// // lets try to insert a person:
	people.set_person( "\"John\"", "\"Doe\"", 36 );

	EXPECT_EQ( 1, people.create_record() );	// create_record should create one record

	people.retrieve_records();
}