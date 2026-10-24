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

TEST( DropStatements, without_a_target_name_will_throw )
{
	EXPECT_THROW( DropTableStatement stmt( "" ), StatementError );
	EXPECT_THROW( DropIndexStatement stmt( "" ), StatementError );
	EXPECT_THROW( DropTriggerStatement stmt( "" ), StatementError );
	EXPECT_THROW( DropViewStatement stmt( "" ), StatementError );
}

TEST( DropStatements, make_correct_default_statements )
{
	EXPECT_EQ( std::string("DROP TABLE IF EXISTS DropObject;"), DropTableStatement( "DropObject" ).get_sql() );
	EXPECT_EQ( std::string("DROP INDEX IF EXISTS DropObject;"), DropIndexStatement( "DropObject" ).get_sql() );
	EXPECT_EQ( std::string("DROP TRIGGER IF EXISTS DropObject;"), DropTriggerStatement( "DropObject" ).get_sql() );
	EXPECT_EQ( std::string("DROP VIEW IF EXISTS DropObject;"), DropViewStatement( "DropObject" ).get_sql() );
}

TEST( DropStatements, add_db_name_correctly )
{
	EXPECT_EQ( std::string("DROP TABLE IF EXISTS TheDB.DropObject;"), DropTableStatement( "DropObject", true, "TheDB" ).get_sql() );
	EXPECT_EQ( std::string("DROP INDEX IF EXISTS TheDB.DropObject;"), DropIndexStatement( "DropObject", true, "TheDB" ).get_sql() );
	EXPECT_EQ( std::string("DROP TRIGGER IF EXISTS TheDB.DropObject;"), DropTriggerStatement( "DropObject", true, "TheDB" ).get_sql() );
	EXPECT_EQ( std::string("DROP VIEW IF EXISTS TheDB.DropObject;"), DropViewStatement( "DropObject", true, "TheDB" ).get_sql() );
}

TEST( DropStatements, remove_the_exists_qualifier )
{
	EXPECT_EQ( std::string("DROP TABLE DropObject;"), DropTableStatement( "DropObject", false ).get_sql() );
	EXPECT_EQ( std::string("DROP INDEX DropObject;"), DropIndexStatement( "DropObject", false ).get_sql() );
	EXPECT_EQ( std::string("DROP TRIGGER DropObject;"), DropTriggerStatement( "DropObject", false ).get_sql() );
	EXPECT_EQ( std::string("DROP VIEW DropObject;"), DropViewStatement( "DropObject", false ).get_sql() );
}

TEST( TransactionStatements, make_correct_default_statements )
{
	EXPECT_EQ( std::string("BEGIN TRANSACTION;"), BeginTransactionStatement().get_sql()  );
	EXPECT_EQ( std::string("BEGIN DEFERED TRANSACTION;"), DeferedTransactionStatement().get_sql() );
	EXPECT_EQ( std::string("BEGIN IMMEDIATE TRANSACTION;"), ImmediateTransactionStatement().get_sql() );
	EXPECT_EQ( std::string("BEGIN EXCLUSIVE TRANSACTION;"),  ExclusiveTransactionStatement().get_sql() );
	EXPECT_EQ( std::string("COMMIT TRANSACTION;"), CommitTransactionStatement().get_sql() );
	EXPECT_EQ( std::string("RELEASE thispoint;"), ReleasepointTransactionStatement().set_savepoint_name("thispoint").get_sql() );
	EXPECT_EQ( std::string("ROLLBACK TRANSACTION;"), RollbackTransactionStatement().get_sql() );
	EXPECT_EQ( std::string("ROLLBACK TRANSACTION TO thispoint;"), RollbackTransactionStatement().set_savepoint_name("thispoint").get_sql() );
	EXPECT_EQ( std::string("SAVEPOINT thispoint;"), SavepointTransactionStatement().set_savepoint_name("thispoint").get_sql() );
}

TEST( SavepointTransactionStatements, with_no_savepoint_will_throw )
{
	EXPECT_THROW( SavepointTransactionStatement().get_sql(), StatementError );
}

TEST( SavepointTransactionStatements, with_a_reset_savepoint_will_throw )
{
	EXPECT_THROW( SavepointTransactionStatement().set_savepoint_name("thispoint").set_savepoint_name("").get_sql(), StatementError );
}

TEST( ColumnDefs, can_create_a_simple_column )
{
	ColumnDef simple_column( "simple", SQLiteTypes::StorageTypes::INTEGER );

	EXPECT_EQ( std::string("simple integer"), simple_column.get_sql() );
}

TEST( CheckConstraint, test )
{
	EXPECT_EQ( CheckConstraint( Expression() ).get_sql(), "check (true)" );
}