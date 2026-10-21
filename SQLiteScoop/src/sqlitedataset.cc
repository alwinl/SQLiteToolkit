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
 *
 *
 */

#include "sqlitedataset.h"
#include "sqliteresolver.h"

#include "sqliteaccess.h"
#include "SQLiteBuilder.h"

#include "iostream"

/* use the default copy constructor for the connection */
SQLiteDataSet::SQLiteDataSet( SQLiteConnection& a_conn, std::string a_table_name ) : connection( a_conn ), table_name( a_table_name)
{
}

void SQLiteDataSet::add_resolver( SQLiteResolver * resolver )
{
	resolvers.push_back( resolver );
}

bool SQLiteDataSet::create_table( bool overwrite, bool temporary )
{
	CreateTableStatement create_stmt( table_name );

	create_stmt.setOverwrite( true );

	for( SQLiteResolver * im : resolvers )
		im->write( create_stmt );

	SQLiteCompiledStatement& compiled = connection.compile( create_stmt.get_statement() );

	if( compiled.step() != SQLiteCompiledStatement::StepResult::ACTION_STATEMENT )
		throw SQLiteAccessError( -1, "Something seriously wrong");

	return (compiled.get_affected_records() == 1);
}



bool SQLiteDataSet::record_create()
{
	InsertStatement insert_stmt( table_name );

	for( SQLiteResolver * im : resolvers )
		im->write( insert_stmt );

	SQLiteCompiledStatement& compiled = connection.compile( insert_stmt.get_statement() );

	if( compiled.step() != SQLiteCompiledStatement::StepResult::ACTION_STATEMENT )
		throw SQLiteAccessError( -1, "Something seriously wrong");

	return (compiled.get_affected_records() == 1);
}

int SQLiteDataSet::select_records()
{
	SimpleSelectStatement stmt( table_name );

	for( SQLiteResolver * im : resolvers )
		im->write( stmt );

	SQLiteCompiledStatement& compiled = connection.compile( stmt.get_statement() );

	while( compiled.step() == SQLiteCompiledStatement::StepResult::VALID_RECORD ) {

		for( SQLiteResolver * im : resolvers )
			im->read( &compiled );

		process_record();
	}

	return 0;
}

int SQLiteDataSet::record_update()
{
	UpdateStatement update_stmt( table_name );

	/* should be wrapped in a transaction
		start transaction
		run through all resolvers
		if any resolver returns an error, rollback transaction
			else commit transaction
	*/

	for( SQLiteResolver * im : resolvers )
		im->write( update_stmt );

	SQLiteCompiledStatement& compiled = connection.compile( update_stmt.get_statement() );

	if( compiled.step() != SQLiteCompiledStatement::StepResult::ACTION_STATEMENT )
		throw SQLiteAccessError( -1, "Something seriously wrong");

	return compiled.get_affected_records();
}

int SQLiteDataSet::record_delete()
{
	/* idea: start transaction here, run through all resolvers.
		If any resolver returns false, rollback transaction, else commit
	*/
	return 0;
}