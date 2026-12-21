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
#include "sqlitebuilder.h"

/** Integer resolver */
int SQLiteIntResolver::write( CreateTableStatement& statement ) { statement.addColumn( ColumnDef( column_name, SQLiteTypes::StorageTypes::INTEGER ) ); return 0; }

int SQLiteIntResolver::write( InsertStatement& statement ) { statement.addAssignment( std::make_pair( column_name, Expression( *value ) ) ); return 0; }
int SQLiteIntResolver::write( SelectStatement& statement ) { return 1; }
// int SQLiteIntResolver::write( SimpleSelectStatement& statement ) { statement.addColumn( column_name ); return 0;  }
int SQLiteIntResolver::write( UpdateStatement& statement ) { statement.addAssignment( std::make_pair( column_name, Expression( *value ) ) ); return 0; }
int SQLiteIntResolver::write( DeleteStatement& statement ) { return 0; }

int SQLiteIntResolver::read( SQLiteCompiledStatement* cursor ) { cursor->read( column_name, value); return 0;  };


/** string resolver */
int SQLiteStringResolver::write( CreateTableStatement& statement ) { statement.addColumn( ColumnDef( column_name, SQLiteTypes::StorageTypes::TEXT ) ); return 0; }

int SQLiteStringResolver::write( InsertStatement& statement ) { statement.addAssignment( std::make_pair( column_name, Expression( *value ) ) ); return 0; }
int SQLiteStringResolver::write( SelectStatement& statement ) { return 1; }
// int SQLiteStringResolver::write( SimpleSelectStatement& statement ) {  statement.addColumn( column_name ); return 0; }
int SQLiteStringResolver::write( UpdateStatement& statement ) { statement.addAssignment( std::make_pair(column_name, Expression( *value ) ) ); return 0; }
int SQLiteStringResolver::write( DeleteStatement& statement ) { return 0; }

int SQLiteStringResolver::read( SQLiteCompiledStatement* cursor ) { cursor->read( column_name, *value); return 0; }

