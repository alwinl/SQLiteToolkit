/*
 * Copyright 2013 Alwin Leerling <dna.leerling@gmail.com>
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

#include "sqliteaccess.h"

#include <string>
#include <map>

#include <chrono>
#include <thread>
#include <algorithm>

#include <sqlite3.h>

class SQLiteCompiledStatement::SQLiteCompiledStatementImpl
{
public:
	SQLiteCompiledStatementImpl( sqlite3 *db_handle, std::string sql );
	virtual ~SQLiteCompiledStatementImpl();

	void set_parameter( std::string parameter, double buffer );
	void set_parameter( std::string parameter, int buffer );
	void set_parameter( std::string parameter, std::string buffer );
	void set_parameter( std::string parameter, void * buffer, int size );

	void unset_parameters();

	int step();
	void rewind();

	void read( std::string column_name, double * buffer );
	void read( std::string column_name, int * buffer );
	void read( std::string column_name, std::string& buffer );
	void read( std::string column_name, void * buffer, int size );

	unsigned long get_insert_id();

	std::vector<std::string> column_names();

private:
	sqlite3_stmt* statement = nullptr;

	bool is_action_statement = true;
	int number_of_fields = -1;
	std::map<std::string,int> columns;
	std::map<std::string,int> parameters;

	void prepare_statement( sqlite3 *db_handle, std::string sql );
	void extract_parameters();
	void extract_columns();

	void extract_fields();
};


SQLiteCompiledStatement::SQLiteCompiledStatement( sqlite3* db_handle, std::string sql )
{
    pimpl = std::make_shared<SQLiteCompiledStatement::SQLiteCompiledStatementImpl>( db_handle, sql );
    if( !pimpl )
        throw SQLiteAccessError( -1, "Invalid pointer" );
}

SQLiteCompiledStatement::SQLiteCompiledStatementImpl::SQLiteCompiledStatementImpl( sqlite3 *db_handle, std::string sql )
{
    prepare_statement( db_handle, sql );

    extract_parameters();
    extract_columns();
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::prepare_statement( sqlite3 *db_handle, std::string sql )
{
	unsigned int locked_count = 0;

	while( locked_count < 3 ) {

		statement = nullptr;
		int status = sqlite3_prepare( db_handle, sql.c_str(), sql.size(), &statement, NULL );

		if( statement == nullptr )
            throw SQLiteAccessError( sqlite3_errcode( db_handle ), sqlite3_errmsg( db_handle ) );

        switch( status ) {
        case SQLITE_OK:
            return;

        case SQLITE_BUSY:
        case SQLITE_LOCKED:
            ++locked_count;
            std::this_thread::sleep_for( std::chrono::milliseconds(5) );
            break;
        default:
            throw SQLiteAccessError( sqlite3_errcode( db_handle ), sqlite3_errmsg( db_handle ) );
        }
	}

    throw SQLiteAccessError( sqlite3_errcode( db_handle ), sqlite3_errmsg( db_handle ) );
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::extract_parameters()
{
	int parameter_count = sqlite3_bind_parameter_count( statement );

    for( int parameter = 0; parameter < parameter_count; parameter++ )
        parameters[ sqlite3_bind_parameter_name( statement, parameter + 1 )] = parameter + 1;	// SQLite's index is 1 based

}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::extract_columns()
{
    /*
     * Pure actionable statements have a column count of zero.
     * If it is not a pure actionable statement, map the column names
     * to column indexes so we can retrieve fields by name
     */
    int column_count = sqlite3_column_count( statement );

    if( column_count != 0 ) {
		is_action_statement = false;
		for( int i = 0; i < column_count; i++ )
			columns[ sqlite3_column_name(statement, i) ] = i;
	}
}

std::vector<std::string> SQLiteCompiledStatement::column_names() { return pimpl->column_names(); }

std::vector<std::string> SQLiteCompiledStatement::SQLiteCompiledStatementImpl::column_names()
{
	std::vector<std::string> names;
    int column_count = sqlite3_column_count( statement );

    if( column_count != 0 ) {
		for( int i = 0; i < column_count; i++ )
			names.emplace_back( sqlite3_column_name(statement, i) );
	}

	return names;
}

SQLiteCompiledStatement::SQLiteCompiledStatementImpl::~SQLiteCompiledStatementImpl()
{
    sqlite3_finalize( statement );
}

//-------------------------------------------------------------------------------------------------
// Parameter manipulation functions
//-------------------------------------------------------------------------------------------------
void SQLiteCompiledStatement::set_parameter( std::string parameter, double buffer ) { pimpl->set_parameter( parameter, buffer ); }

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::set_parameter(std::string parameter, double buffer)
{
	sqlite3_bind_double( statement, parameters[ parameter ], buffer );
}


void SQLiteCompiledStatement::set_parameter( std::string parameter, int buffer ) { pimpl->set_parameter( parameter, buffer ); }

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::set_parameter(std::string parameter, int buffer)
{
	sqlite3_bind_int( statement, parameters[ parameter ], buffer );
}


void SQLiteCompiledStatement::set_parameter( std::string parameter, std::string buffer ) { pimpl->set_parameter( parameter, buffer ); }

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::set_parameter(std::string parameter, std::string buffer)
{
	sqlite3_bind_text( statement, parameters[ parameter ], buffer.c_str(), buffer.size(), SQLITE_TRANSIENT );
}


void SQLiteCompiledStatement::set_parameter( std::string parameter, void * buffer, int size ) { pimpl->set_parameter( parameter, buffer, size); }

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::set_parameter(std::string parameter, void * buffer, int size)
{
	sqlite3_bind_blob( statement, parameters[ parameter ], buffer, size, SQLITE_TRANSIENT);
}


void SQLiteCompiledStatement::unset_parameters() { pimpl->unset_parameters(); };

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::unset_parameters()
{
	sqlite3_clear_bindings( statement );
}


//-------------------------------------------------------------------------------------------------
// Navigation functions step and rewind
//-------------------------------------------------------------------------------------------------
int SQLiteCompiledStatement::step() { return pimpl->step(); }

int SQLiteCompiledStatement::SQLiteCompiledStatementImpl::step()
{
	int locked_count = 0;
	int status;
    sqlite3 * handle = sqlite3_db_handle( statement );

	while( locked_count < 3 ) {

		status = sqlite3_step( statement );

		switch( status ) {
		case SQLITE_ROW:
			extract_fields();
			return SQLiteCompiledStatement::VALID_RECORD;

		case SQLITE_DONE:
		    if( is_action_statement ) {
                int affected_records = sqlite3_changes( handle );
                return affected_records;
		    } else
                return SQLiteCompiledStatement::END_OF_RECORDS;

		case SQLITE_ERROR:
		case SQLITE_MISUSE:
			throw SQLiteAccessError( status, sqlite3_errmsg( handle ));

		case SQLITE_BUSY:
		case SQLITE_LOCKED:
			++locked_count;
            std::this_thread::sleep_for( std::chrono::milliseconds(5) );
			break;

		default:
			throw SQLiteAccessError( status, "Unknown status" );
		}
	}

    throw SQLiteAccessError( status, sqlite3_errmsg( handle ));
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::extract_fields()
{
	if( number_of_fields != -1 )
        return;

    number_of_fields = sqlite3_data_count( statement );

    for( int field_idx = 0; field_idx < number_of_fields; field_idx++ )
        columns[ sqlite3_column_name(statement, field_idx) ] = field_idx;
}


void SQLiteCompiledStatement::rewind() { pimpl->rewind(); };

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::rewind()
{
	sqlite3_reset( statement );
}

//-------------------------------------------------------------------------------------------------
// Field value retrieval functions
//-------------------------------------------------------------------------------------------------
void SQLiteCompiledStatement::read( std::string column_name, double * buffer ) { pimpl->read( column_name, buffer ); }

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::read(std::string column_name, double * buffer)
{
	*buffer = sqlite3_column_double( statement, columns[ column_name ] );
}

void SQLiteCompiledStatement::read( std::string column_name, int * buffer ) { pimpl->read( column_name, buffer ); }

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::read(std::string column_name, int * buffer)
{
	*buffer = sqlite3_column_int( statement, columns[ column_name ] );
}

void SQLiteCompiledStatement::read( std::string column_name, std::string& buffer ) { pimpl->read( column_name, buffer ); }

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::read(std::string column_name, std::string& buffer)
{
	if( sqlite3_column_type( statement, columns[ column_name ] ) == SQLITE_NULL )
		buffer = "(NULL)";
	else
		buffer = (char *)sqlite3_column_text( statement, columns[ column_name ] );
}

void SQLiteCompiledStatement::read( std::string column_name, void * buffer, int size ) { pimpl->read( column_name, buffer, size ); }

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::read(std::string column_name, void * buffer, int size)
{
    std::fill_n( (char *)buffer, size, '\0' );

	if( sqlite3_column_type( statement, columns[ column_name ] ) != SQLITE_NULL ) {

		char * src = (char *)sqlite3_column_blob( statement, columns[ column_name ] );		// force the result into the desired format

		// protect the buffer from overflowing
        int numBytes;
		if( (numBytes = sqlite3_column_bytes( statement, columns[ column_name ] )) > size )
			numBytes = size;

        std::copy_n( src, numBytes, (char *)buffer );      // new code
	}
}

unsigned long SQLiteCompiledStatement::get_insert_id() { return pimpl->get_insert_id(); }

unsigned long SQLiteCompiledStatement::SQLiteCompiledStatementImpl::get_insert_id()
{
    return sqlite3_last_insert_rowid( sqlite3_db_handle( statement ) );
}



/**
 * @file sqlitstatement.cc Layer 1: database access layer
 *
 * <p>whatwasithinking entry:</p>
 * Using pimpl's in SQLiteStatement and SQLiteConnection for three reasons:
 * 1. It encapsulates sqlite3 objects so I do not need to include the sqlite3.h file in this header.
 * 2. Makes the objects cheap to copy so clients don't have to worry about coping costs
 * 3. Enables me to use shared_ptrs which does the following:
 * 	1. simplifies resource management (no delete necessary)
 * 	2. pimpl is reference counted, thus the default copy constructors and assignment operators of classes
 * 	   SQLiteCompiledStatement and SQLiteConnection are perfectly adequate.
 *
 * So clients can store complete SQLiteStatement and SQLiteConnection objects, use temporaries and assign to
 * their hearts content without any resource management or bloat worries.
 * The only (theoretical) concern would be efficiency because of an extra level of indirection.
 */



/**
    @file sqliteaccess.cpp	layer 1 access to a sqlite3 database.

    @mainpage
    SQLiteAccess is a toolkit to access SQLite databases. This toolkit
    comprises three main classes, a utility class and a minor class.

    The three main classes are:
    <ul>
    <li>SQLiteConnection. This class encapsulates a link to the database system.
    It is through this class that you access the system.</li>
    <li>SQLiteCompiledStatement. This class is produced by calling SQLiteConnection member function "compile"
    and comprises an executable chunk to do a specific task.</li>
    <li>SQLiteStatement is a base class. It defines the input to the SQLiteConnection compile function.
    To create specific SQL statements, derive from this class.</li>
    </ul>

    The utility class is:
    <ul>
    <li>SQLiteError. This is an exception class, thrown by the system.</li>
    </ul>

    The minor class is:
    <ul>
    <li>SQLiteStatementString. This class is both an example of how to derive from SQLiteStatement and
    to be used as a generic tool to create statements.</li>
    </ul>


    <h2>Workflow:</h2>

    <ul>
    <li>Create a database (connection) by instantiating an object of type SQLiteConnection.</li>
    <li>Create SQLiteStatement derived objects and pass these to the SQLiteConnection objects compile function.</li>
    <li>Call the step function of the returned SQLiteCompiledStatement to execute.</li>
    </ul>
 */

