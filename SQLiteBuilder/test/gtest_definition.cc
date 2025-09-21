/*
 * gtest_definition.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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

TEST( SQLiteBuilderTest, NoTableNameTest )
{
	try {
		DropTableStatement stmt( "" );
		stmt.get_statement();
	}
	catch( StatementError& e ) {
		EXPECT_EQ( std::string("*** Error occurred: No drop object name defined"), e.details() );
        return;
	}

	FAIL() << "Exception should have been generated";
}

TEST( SQLiteBuilderTest, SimpleDropTests )
{
	EXPECT_EQ( std::string("DROP TABLE IF EXISTS DropObject;"), DropTableStatement( "DropObject" ).get_statement() );
	EXPECT_EQ( std::string("DROP INDEX IF EXISTS DropObject;"), DropIndexStatement( "DropObject" ).get_statement() );
	EXPECT_EQ( std::string("DROP TRIGGER IF EXISTS DropObject;"), DropTriggerStatement( "DropObject" ).get_statement() );
	EXPECT_EQ( std::string("DROP VIEW IF EXISTS DropObject;"), DropViewStatement( "DropObject" ).get_statement() );
	EXPECT_EQ( std::string("DROP VIEW IF EXISTS theDB.DropObject;"), DropViewStatement( "DropObject", true, "theDB" ).get_statement() );
	EXPECT_EQ( std::string("DROP VIEW DropObject;"), DropViewStatement( "DropObject", false ).get_statement() );
	EXPECT_EQ( std::string("DROP INDEX IF EXISTS DropObject;"), DropIndexStatement( "DropObject", true ).get_statement() );
}

TEST( SQLiteBuilderTest, TransactionTests )
{
	EXPECT_EQ( std::string("BEGIN TRANSACTION;"), BeginTransactionStatement().get_statement()  );
	EXPECT_EQ( std::string("BEGIN DEFERED TRANSACTION;"), DeferedTransactionStatement().get_statement() );
	EXPECT_EQ( std::string("BEGIN IMMEDIATE TRANSACTION;"), ImmediateTransactionStatement().get_statement() );
	EXPECT_EQ( std::string("BEGIN EXCLUSIVE TRANSACTION;"),  ExclusiveTransactionStatement().get_statement() );
	EXPECT_EQ( std::string("COMMIT TRANSACTION;"), CommitTransactionStatement().get_statement() );
	EXPECT_EQ( std::string("RELEASE thispoint;"), ReleasepointTransactionStatement().set_savepoint_name("thispoint").get_statement() );
	EXPECT_EQ( std::string("ROLLBACK TRANSACTION;"), RollbackTransactionStatement().get_statement() );
	EXPECT_EQ( std::string("ROLLBACK TRANSACTION TO thispoint;"), RollbackTransactionStatement().set_savepoint_name("thispoint").get_statement() );
	EXPECT_EQ( std::string("SAVEPOINT thispoint;"), SavepointTransactionStatement().set_savepoint_name("thispoint").get_statement() );
}

TEST( SQLiteBuilderTest, InvalidSavePointConstructionTest )
{
	try {
		SavepointTransactionStatement().get_statement();
		FAIL() << "Exception should have been generated";
	}
	catch( StatementError& e ) {
		EXPECT_EQ( std::string("*** Error occurred: No Savepoint name defined"), e.details() );
	}
}

TEST( SQLiteBuilderTest, InvalidSavePointTest )
{
	try {
		SavepointTransactionStatement().set_savepoint_name("thispoint").set_savepoint_name("").get_statement();
		FAIL() << "Exception should have been generated";
	}
	catch( StatementError& e ) {
		EXPECT_EQ( std::string("*** Error occurred: No Savepoint name defined"), e.details() );
	}
}

TEST( SQLiteBuilderTest, create_a_simple_column )
{
	ColumnDef simple_column( "simple", "integer" );

	EXPECT_EQ( std::string("simple integer"), std::string(simple_column) );
}

