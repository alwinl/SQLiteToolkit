/*
 * int_createtable.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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
#include "SQLiteBuilder.h"

TEST( IntCreateTable, can_create_a_table_in_a_database )
{
	SQLiteConnection db( ":memory:" );

	CreateTableStatement persons = CreateTableStatement( "persons" );

	 persons
		.addColumn( ColumnDef("firstname", SQLiteTypes::StorageTypes::TEXT) )
		.addColumn( ColumnDef( "lastname", SQLiteTypes::StorageTypes::TEXT ) )
		.addColumn( ColumnDef( "age", SQLiteTypes::StorageTypes::INTEGER ) )
		.addColumn( ColumnDef( "height", SQLiteTypes::StorageTypes::REAL ) )
	;

	EXPECT_NO_THROW (
		SQLiteCompiledStatement & create_person_table = db.compile( persons.get_sql() );

		EXPECT_EQ( SQLiteCompiledStatement::StepResult::ACTION_STATEMENT, create_person_table.step() );
	);

}