/*
 * gtest_statement.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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

using namespace std;

struct tagPersonRecord {
	string firstname;
	string lastname;
	int age;
	double height;
	char picture[4];
} personrecords[] = {
	{ "John",   "Doe", 49, 180.25, { 0x01, 0x02, 0x03, 0x04 },	},
	{ "Jane",   "Doe", 44, 170.65, { 0x05, 0x06, 0x07, 0x08 },	},
	{ "Junior", "Doe",  7, 120.45, { 0x09, 0x10, 0x11, 0x12 },	},
};

class StatementTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        try {
            conn = new SQLiteConnection( "test_statement.db" );

            SQLiteStatementString temp = SQLiteStatementString("create table if not exists persons (firstname text, lastname text, age integer, height double, picture blob)");
            SQLiteCompiledStatement * statement = conn->compile( temp );

            statement->step();

            delete statement;
        }
        catch( SQLiteAccessError& e ) {
            FAIL() << e.details();
        }
        catch( ... ) {
            FAIL() << "Unknown exception thrown.";
        }
    };

    void TearDown() override
    {
        delete conn;
        remove("test_statement.db");
    };
    
    SQLiteConnection * conn;
};


/**------------------------------------------------------------------------------------------------
 * \brief Construct parametrised statements and execute them.
 *
 * First insert a couple of records in a table.
 * Next retrieve inserted records and read them into record variables.
 * Then compare what was written with what was read.
 */
TEST_F( StatementTest,  ParameterTest )
{
	try {
	    SQLiteStatementString insert_sql = SQLiteStatementString("insert into persons (firstname, lastname, age, height, picture) values ($FNAME, $LNAME, $AGE, $HEIGHT, $PICTURE)");
		SQLiteCompiledStatement * insert_statement = conn->compile( insert_sql );

		for( unsigned int i=0; i< (sizeof(personrecords)/sizeof(personrecords[0])); i++ ) {
			insert_statement->set_parameter(std::string("$FNAME"), personrecords[i].firstname);
			insert_statement->set_parameter(std::string("$LNAME"), personrecords[i].lastname);
			insert_statement->set_parameter(std::string("$AGE"), personrecords[i].age );
			insert_statement->set_parameter(std::string("$HEIGHT"), personrecords[i].height );
			insert_statement->set_parameter(std::string("$PICTURE"), personrecords[i].picture, 4 );

            EXPECT_EQ( 1, insert_statement->step() );

            unsigned long expected = i + 1;
            unsigned long actual = insert_statement->get_insert_id();

            EXPECT_EQ( expected, actual );

			insert_statement->rewind();
		}

		delete insert_statement;

	    SQLiteStatementString select_sql = SQLiteStatementString("select * from persons");
		SQLiteCompiledStatement * select_statement = conn->compile( select_sql );

		unsigned int i = 0;
		while( select_statement->step() ) {

            struct tagPersonRecord aPerson;

			select_statement->read("firstname", aPerson.firstname);
			select_statement->read("lastname", aPerson.lastname);
			select_statement->read("height", &aPerson.height);
			select_statement->read("age", &aPerson.age);
			select_statement->read("picture", aPerson.picture, 4);

			EXPECT_EQ( personrecords[i].firstname, aPerson.firstname );
			EXPECT_EQ( personrecords[i].lastname, aPerson.lastname );
			EXPECT_EQ( personrecords[i].height, aPerson.height );
			EXPECT_EQ( personrecords[i].age, aPerson.age );
			// EXPECT_EQ( 0, std::memcmp( aPerson.picture, personrecords[i].picture, 4) );
			EXPECT_EQ( true, equal( &aPerson.picture[0], &aPerson.picture[4], personrecords[i].picture ) );

			i++;
		}

		delete select_statement;

		EXPECT_EQ( (unsigned int)3, i );
	}
	catch( SQLiteAccessError& e ) {
		FAIL() << e.details();
	}
}
