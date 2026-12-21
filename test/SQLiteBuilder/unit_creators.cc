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

#include "sqlitebuilder.h"

TEST(SQLiteTypes, generate_correct_sql )
{
	EXPECT_EQ( SQLiteTypes(SQLiteTypes::StorageTypes::NONE ).get_sql(), "" );
	EXPECT_EQ( SQLiteTypes(SQLiteTypes::StorageTypes::INTEGER ).get_sql(), "integer" );
	EXPECT_EQ( SQLiteTypes(SQLiteTypes::StorageTypes::TEXT ).get_sql(), "text" );
	EXPECT_EQ( SQLiteTypes(SQLiteTypes::StorageTypes::BLOB ).get_sql(), "blob" );
	EXPECT_EQ( SQLiteTypes(SQLiteTypes::StorageTypes::REAL ).get_sql(), "real" );
	EXPECT_EQ( SQLiteTypes(SQLiteTypes::StorageTypes::NUMERIC ).get_sql(), "numeric");
}

TEST( ConflictClauses, generate_correct_sql )
{
	EXPECT_EQ( ConflictClause( ConflictClause::ResolutionType::NONE ).get_sql(), "" );
	EXPECT_EQ( ConflictClause( ConflictClause::ResolutionType::ROLLBACK ).get_sql(), " on conflict rollback" );
	EXPECT_EQ( ConflictClause( ConflictClause::ResolutionType::ABORT ).get_sql(), "" );
	EXPECT_EQ( ConflictClause( ConflictClause::ResolutionType::FAIL ).get_sql(), " on conflict fail" );
	EXPECT_EQ( ConflictClause( ConflictClause::ResolutionType::IGNORE ).get_sql(), " on conflict ignore" );
	EXPECT_EQ( ConflictClause( ConflictClause::ResolutionType::REPLACE ).get_sql(), " on conflict replace");
}

TEST(IndexedColumns, need_an_expression )
{
	EXPECT_THROW( IndexedColumn(""), StatementError );

	EXPECT_EQ( IndexedColumn("lastname").get_sql(), "lastname" );

	EXPECT_EQ( IndexedColumn( Expression( 42) ).get_sql(), "42" );
}

TEST(IndexedColumns, can_have_a_collation_name )
{
	IndexedColumn indexed_column("lastname");

	indexed_column.setCollation( "the_name" );

	EXPECT_EQ( indexed_column.get_sql(), "lastname collate the_name" );
}

TEST(IndexedColumns, can_be_descending )
{
	IndexedColumn indexed_column("lastname");

	indexed_column.setDescending( true );

	EXPECT_EQ( indexed_column.get_sql(), "lastname desc" );
}

TEST(IndexedColumns, can_be_modified )
{
	IndexedColumn indexed_column("lastname");

	indexed_column.setCollation( "the_name" );
	EXPECT_EQ( indexed_column.get_sql(), "lastname collate the_name" );

	indexed_column.setCollation( "" );
	EXPECT_EQ( indexed_column.get_sql(), "lastname" );

	indexed_column.setDescending( true );
	EXPECT_EQ( indexed_column.get_sql(), "lastname desc" );

	indexed_column.setCollation( "hello" );
	EXPECT_EQ( indexed_column.get_sql(), "lastname collate hello desc" );
}

TEST( ColumnConstraints, can_construct )
{
	EXPECT_EQ( ColumnConstraint::make_primary().get_sql(), "primary key" );
	EXPECT_EQ( ColumnConstraint::make_notnull().get_sql(), " not null " );
	EXPECT_EQ( ColumnConstraint::make_unique().get_sql(), " unique " );
	EXPECT_EQ( ColumnConstraint::make_check( Expression("age") == Expression("42") ).get_sql(), " check( (age) == (42) )" );
	EXPECT_EQ( ColumnConstraint::make_default( Expression(EXPR_NULL)).get_sql(), " default( NULL )" );
	EXPECT_EQ( ColumnConstraint::make_collate( "sorter").get_sql(), " collate sorter" );
	EXPECT_EQ( ColumnConstraint::make_foreign_key( ).get_sql(), "" );
	EXPECT_EQ( ColumnConstraint::make_generated( Expression(EXPR_TRUE)).get_sql(), " as ( true )" );
}

TEST( ColumnConstraints, can_manipulate_flags )
{
	ColumnConstraint primary_constraint = ColumnConstraint::make_primary( );
	primary_constraint.setResolutionType( ConflictClause::ResolutionType::FAIL );

	EXPECT_EQ( primary_constraint.get_sql(), "primary key on conflict fail" );

	primary_constraint.setAutoInc( true );
	EXPECT_EQ( primary_constraint.get_sql(), "primary key on conflict fail autoincrement" );

	primary_constraint.setAutoInc( false );
	primary_constraint.setDescending( true );
	EXPECT_EQ( primary_constraint.get_sql(), "primary key desc on conflict fail" );
}

TEST( TableConstraint, can_construct )
{
	EXPECT_EQ( TableConstraint::make_primary( Expression("hello") ).get_sql(), "primary key( hello )" );
	EXPECT_EQ( TableConstraint::make_unique( Expression("hello") ).get_sql(), "unique( hello )" );
	EXPECT_EQ( TableConstraint::make_check( Expression("hello") ).get_sql(), "check( hello )" );
	EXPECT_EQ( TableConstraint::make_foreign_key( "hello" ).get_sql(), "foreign key( hello )" );
}

TEST( TableConstraint, can_have_conflict_clause )
{
	TableConstraint primary_constraint = TableConstraint::make_primary( Expression("hello"), ConflictClause::ResolutionType::FAIL );
	TableConstraint unique_constraint = TableConstraint::make_unique( Expression("hello"), ConflictClause::ResolutionType::REPLACE );

	EXPECT_EQ( primary_constraint.get_sql(), "primary key( hello ) on conflict fail" );
	EXPECT_EQ( unique_constraint.get_sql(), "unique( hello ) on conflict replace" );
}

TEST( TableConstraint, primary_can_have_auto_increment )
{
	TableConstraint constraint = TableConstraint::make_primary( Expression("hello") );

	constraint.add_indexed_column( IndexedColumn("lastname") );
	EXPECT_EQ( constraint.get_sql(), "primary key( hello, lastname )" );

	constraint.set_primary_autoinc( true );
	EXPECT_EQ( constraint.get_sql(), "primary key( hello autoincrement )" );

	constraint.set_primary_autoinc( false );
	EXPECT_EQ( constraint.get_sql(), "primary key( hello, lastname )" );
}

TEST( TableConstraint, foreign_can_have_multiple_keys )
{
	TableConstraint constraint = TableConstraint::make_foreign_key( "name" );

	constraint.add_column_name( "address" );
	EXPECT_EQ( constraint.get_sql(), "foreign key( name, address )" );
}

TEST( CreatorConstructors, without_a_name_will_throw )
{
	EXPECT_THROW( CreateTableStatement(""), StatementError );
	EXPECT_THROW( CreateIndexStatement("", ""), StatementError );
	// EXPECT_THROW( CreateViewStatement("", SelectStatement(SelectCore(SingleSource("people")))), StatementError );
	EXPECT_THROW( CreateTriggerStatement( "", CreateTriggerStatement::eTriggerSignals::DELETE, "" ), StatementError );
}

TEST( CreatorConstructors, starting_with_reserved_prefix_will_throw )
{
	EXPECT_THROW( CreateTableStatement("sqlite_"), StatementError );
	EXPECT_THROW( CreateIndexStatement("sqlite_", ""), StatementError );
	// EXPECT_THROW( CreateViewStatement("sqlite_", SelectStatement(SelectCore(SingleSource("people")))), StatementError );
	EXPECT_THROW( CreateTriggerStatement( "sqlite_", CreateTriggerStatement::eTriggerSignals::DELETE, "" ), StatementError );
}

TEST( CreatorConstructors, with_invalid_schema_will_throw )
{
	EXPECT_THROW( CreateTableStatement("people", "wrong"), StatementError );
	EXPECT_THROW( CreateIndexStatement("person_index", "", "wrong"), StatementError );
	// EXPECT_THROW( CreateViewStatement("person_view", SelectStatement(SelectCore(SingleSource("people", ""))), "wrong"), StatementError );
	EXPECT_THROW( CreateTriggerStatement( "person_trigger", CreateTriggerStatement::eTriggerSignals::DELETE, "", "wrong" ), StatementError );
}

TEST( CreatorConstructors, index_and_trigger_creators_needs_a_table_name)
{
	EXPECT_NO_THROW( CreateIndexStatement("person_index", "people") );
	EXPECT_NO_THROW( CreateTriggerStatement( "person_trigger", CreateTriggerStatement::eTriggerSignals::DELETE, "people" ) );
}

TEST( CreatorConstructors, the_view_creator_needs_a_select_statement)
{
	// EXPECT_NO_THROW( CreateViewStatement( "person_view", SelectCore(SingleSource("people") ) ) );
}

TEST( CreatorConstructors, with_a_name_will_succeed )
{
	EXPECT_NO_THROW( CreateTableStatement("people") );
	EXPECT_NO_THROW( CreateIndexStatement("person_index", "people") );
	// EXPECT_NO_THROW( CreateViewStatement("person_view", SelectStatement(SelectCore(SingleSource("people")))) );
	EXPECT_NO_THROW( CreateTriggerStatement( "person_trigger", CreateTriggerStatement::eTriggerSignals::DELETE, "people" ) );
}

TEST( CreatorConstructors, with_temp_or_main_schemas_will_succeed )
{
	EXPECT_NO_THROW( CreateTableStatement("people", "temp") );
	EXPECT_NO_THROW( CreateIndexStatement("person_index", "people", "temp") );
	// EXPECT_NO_THROW( CreateViewStatement("person_view", SelectStatement(SelectCore(SingleSource("people"))), "temp") );
	EXPECT_NO_THROW( CreateTriggerStatement( "person_trigger", CreateTriggerStatement::eTriggerSignals::DELETE, "people", "temp" ) );

	EXPECT_NO_THROW( CreateTableStatement("people", "main") );
	EXPECT_NO_THROW( CreateIndexStatement("people_index", "people", "main") );
	// EXPECT_NO_THROW( CreateViewStatement("person_view", SelectStatement(SelectCore(SingleSource("people"))), "main") );
	EXPECT_NO_THROW( CreateTriggerStatement( "person_trigger", CreateTriggerStatement::eTriggerSignals::DELETE, "people", "main" ) );
}

TEST( CreateTableStatements, without_columns_or_select_will_throw )
{
	EXPECT_THROW( CreateTableStatement("people").get_sql(), StatementError );
}

TEST( CreateTableStatements, with_table_name_and_column_will_produce_sql )
{
	CreateTableStatement statement( "people" );

	statement.addColumn( ColumnDef( "lastname", SQLiteTypes::StorageTypes::TEXT ) );

	EXPECT_EQ( statement.get_sql(), "create table people( lastname text );" );
}

TEST( CreateTableStatements, with_table_name_and_a_select_statement_will_produce_sql )
{
	// CreateTableStatement statement( "people_backup" );

	// SelectStatement stmt(SelectCore(SingleSource("people")));

	// statement.setSelectStatement( stmt );

	// EXPECT_EQ( statement.get_sql(), "create table people_backup as SELECT * FROM people;" );
}


TEST( CreateTableStatements, with_multiple_columns_will_produce_sql )
{
	CreateTableStatement statement( "people" );

	statement.addColumn( ColumnDef( "firstname", SQLiteTypes::StorageTypes::TEXT ) );
	statement.addColumn( ColumnDef( "lastname", SQLiteTypes::StorageTypes::TEXT ) );
	statement.addColumn( ColumnDef( "age", SQLiteTypes::StorageTypes::INTEGER ) );
	statement.addColumn( ColumnDef( "height", SQLiteTypes::StorageTypes::REAL ) );

	EXPECT_EQ( statement.get_sql(), "create table people( firstname text, lastname text, age integer, height real );" );
}

TEST( CreateTableStatements, can_modify_flags )
{
	CreateTableStatement statement( "people" );
	statement.addColumn( ColumnDef( "lastname", SQLiteTypes::StorageTypes::TEXT ) );

	statement.setTempory( true );
	EXPECT_EQ( statement.get_sql(), "create table temp.people( lastname text );" );

	statement.setOverwrite( false );
	EXPECT_EQ( statement.get_sql(), "create table if not exists temp.people( lastname text );" );

	statement.setTempory( false );
	EXPECT_EQ( statement.get_sql(), "create table if not exists people( lastname text );" );

	statement.setOverwrite( true );
	EXPECT_EQ( statement.get_sql(), "create table people( lastname text );" );
}

TEST( CreateTableStatements, can_add_constraints )
{
	CreateTableStatement statement( "people" );

	statement.addColumn( ColumnDef( "firstname", SQLiteTypes::StorageTypes::TEXT ) );
	statement.addColumn( ColumnDef( "lastname", SQLiteTypes::StorageTypes::TEXT ) );
	statement.addColumn( ColumnDef( "age", SQLiteTypes::StorageTypes::INTEGER ) );
	statement.addColumn( ColumnDef( "height", SQLiteTypes::StorageTypes::REAL ) );


	statement.addConstraint( TableConstraint::make_check( Expression( "lastname") == Expression("\'Jones\'") ) );

	EXPECT_EQ( statement.get_sql(), "create table people( firstname text, lastname text, age integer, height real, check( (lastname) == ('Jones') ) );" );
}

