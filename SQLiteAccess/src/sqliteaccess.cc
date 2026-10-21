/*
 * Copyright 2021 Alwin Leerling <dna.leerling@gmail.com>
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
 * @file sqliteaccess.cc Layer 1: database access layer
 *
 * <p>whatwasithinking entry:</p>
 * By using (opaque) pimpl's in SQLiteCompiledStatement and SQLiteConnection
 * I can fully encapsulate anything sqlite3 related
 * without any sqlite3 implementation details visible to the clients.
 */

#include "sqliteaccess.h"

#include <algorithm>
#include <chrono>
#include <map>
#include <string>
#include <thread>

#include <sqlite3.h>

struct SQLiteStatementDeleter
{
    void operator()( sqlite3_stmt* statement ) const noexcept
    {
        if( statement )
            sqlite3_finalize( statement );
    }
};

using SQLiteStatementPtr = std::unique_ptr<sqlite3_stmt, SQLiteStatementDeleter>;


class SQLiteConnection::SQLiteConnectionImpl
{
public:
	SQLiteConnectionImpl( const std::string &url );
	~SQLiteConnectionImpl();

	SQLiteCompiledStatement &compile( const std::string &sql );
	void release( SQLiteCompiledStatement &statement );

private:
	sqlite3 *db_handle = nullptr;

	std::vector<std::unique_ptr<SQLiteCompiledStatement>> statements;
};

class SQLiteCompiledStatement::SQLiteCompiledStatementImpl
{
public:
	SQLiteCompiledStatementImpl( sqlite3 *db_handle, const std::string &sql );

	void set_parameter( const std::string &parameter, double buffer );
	void set_parameter( const std::string &parameter, int buffer );
	void set_parameter( const std::string &parameter, const std::string &buffer );
	void set_parameter( const std::string &parameter, const void *buffer, int size );

	void unset_parameters();

	SQLiteCompiledStatement::StepResult step();
	void rewind();

	void read( const std::string &column_name, double *buffer );
	void read( const std::string &column_name, int *buffer );
	void read( const std::string &column_name, std::string &buffer );
	void read( const std::string &column_name, void *buffer, int size );

	unsigned long get_insert_id();
	int get_affected_records();

	std::vector<std::string> get_column_names();

private:
	SQLiteStatementPtr statement = nullptr;

	bool is_action_statement = true;
	int affected_records = 0;
	int number_of_fields = -1;
	std::map<std::string, int> columns;
	std::map<std::string, int> parameters;

	void extract_fields();
};

/**--------------------------------------------------------------------------*/

SQLiteConnection::SQLiteConnection( const std::string &url ) : pimpl( std::make_unique<SQLiteConnectionImpl>( url ) ) {}
SQLiteConnection::~SQLiteConnection() = default;

SQLiteConnection::SQLiteConnection( SQLiteConnection && ) noexcept = default;
SQLiteConnection &SQLiteConnection::operator=( SQLiteConnection && ) noexcept = default;

SQLiteCompiledStatement &SQLiteConnection::compile( const std::string &sql ) { return pimpl->compile( sql ); }
void SQLiteConnection::release( SQLiteCompiledStatement &statement ) { pimpl->release( statement ); }

/**--------------------------------------------------------------------------*/

SQLiteCompiledStatement::SQLiteCompiledStatement( std::unique_ptr<SQLiteCompiledStatementImpl> pimpl_ ) : pimpl( std::move( pimpl_ ) ) { }
SQLiteCompiledStatement::~SQLiteCompiledStatement() = default;

void SQLiteCompiledStatement::set_parameter( const std::string &parameter, double buffer ) { pimpl->set_parameter( parameter, buffer ); }
void SQLiteCompiledStatement::set_parameter( const std::string &parameter, int buffer ) { pimpl->set_parameter( parameter, buffer ); }
void SQLiteCompiledStatement::set_parameter( const std::string &parameter, const std::string& buffer ) { pimpl->set_parameter( parameter, buffer ); }
void SQLiteCompiledStatement::set_parameter( const std::string &parameter, const void *buffer, int size ) { pimpl->set_parameter( parameter, buffer, size ); }

void SQLiteCompiledStatement::unset_parameters() { pimpl->unset_parameters(); };

SQLiteCompiledStatement::StepResult SQLiteCompiledStatement::step() { return pimpl->step(); }
void SQLiteCompiledStatement::rewind() { pimpl->rewind(); };

void SQLiteCompiledStatement::read( const std::string &column_name, double *buffer ) { pimpl->read( column_name, buffer ); }
void SQLiteCompiledStatement::read( const std::string &column_name, int *buffer ) { pimpl->read( column_name, buffer ); }
void SQLiteCompiledStatement::read( const std::string &column_name, std::string& buffer ) { pimpl->read( column_name, buffer ); }
void SQLiteCompiledStatement::read( const std::string &column_name, void *buffer, int size ) { pimpl->read( column_name, buffer, size ); }

unsigned long SQLiteCompiledStatement::get_insert_id() { return pimpl->get_insert_id(); }
int SQLiteCompiledStatement::get_affected_records() { return pimpl->get_affected_records(); }
std::vector<std::string> SQLiteCompiledStatement::get_column_names() { return pimpl->get_column_names(); }

/**--------------------------------------------------------------------------*/

SQLiteConnection::SQLiteConnectionImpl::SQLiteConnectionImpl( const std::string &url ) : db_handle( nullptr )
{
	if( url.empty() )
		throw SQLiteAccessError( 0, "Empty database file name" );

	sqlite3 *handle = nullptr;
	const int result = sqlite3_open( url.c_str(), &handle );

	if( !handle )
		throw SQLiteAccessError( SQLITE_NOMEM, "Failed to allocate SQLite database handle" );

	if( result != SQLITE_OK ) {

		const int error_code = sqlite3_errcode( handle );
		const std::string message = sqlite3_errmsg( handle );

		sqlite3_close( handle );

		throw SQLiteAccessError( error_code, message );
	}

	db_handle = handle;
}

SQLiteConnection::SQLiteConnectionImpl::~SQLiteConnectionImpl()
{
	statements.clear();

	sqlite3_close_v2( db_handle );
}

SQLiteCompiledStatement &SQLiteConnection::SQLiteConnectionImpl::compile( const std::string& sql )
{
	auto impl = std::make_unique<SQLiteCompiledStatement::SQLiteCompiledStatementImpl>( db_handle, sql );

	auto compiled = std::make_unique<SQLiteCompiledStatement>( std::move( impl ) );

	statements.emplace_back( std::move( compiled ) );

	return *( statements.back() );
}

void SQLiteConnection::SQLiteConnectionImpl::release( SQLiteCompiledStatement &statement )
{
	auto statement_is_owned = [&statement]( const auto &owned ) { return owned.get() == &statement; };

	const auto it = std::find_if( statements.begin(), statements.end(), statement_is_owned );

	if( it == statements.end() )
		throw SQLiteAccessError( -1, "Statement isn't owned by this handle" );

	statements.erase( it );
}

/**--------------------------------------------------------------------------*/

SQLiteCompiledStatement::SQLiteCompiledStatementImpl::SQLiteCompiledStatementImpl( sqlite3 *db_handle,
																				   const std::string &sql )
{
	int status;

	for( size_t locked_count = 0; locked_count < 3; ++locked_count ) {

		sqlite3_stmt *raw_statement = nullptr;

		status = sqlite3_prepare_v2( db_handle, sql.c_str(), -1, &raw_statement, NULL );

		SQLiteStatementPtr local_statement(raw_statement);		// Wrap in a unique_ptr

		switch( status ) {
		case SQLITE_BUSY:
		case SQLITE_LOCKED:
			std::this_thread::sleep_for( std::chrono::milliseconds( 5 ) );
			break;

		case SQLITE_OK:
			{
				if( !local_statement )
					throw SQLiteAccessError( SQLITE_ERROR, sql + " did not produce a statement" );

				std::map<std::string, int> local_parameters;
				const int parameter_count = sqlite3_bind_parameter_count( local_statement.get() );

				for( int parameter = 0; parameter < parameter_count; parameter++ ) {
					const char *name = sqlite3_bind_parameter_name( local_statement.get(), parameter + 1 );
					if( !name )
						throw std::invalid_argument( "We do not accept nameless parameters" );

					local_parameters.insert( std::pair( name, parameter + 1 ) ); // SQLite's index is 1 based
				}

				/*
				* Pure actionable statements have a column count of zero.
				* If it is not a pure actionable statement, map the column names
				* to column indexes so we can retrieve fields by name
				*/
				std::map<std::string, int> local_columns;
				const int column_count = sqlite3_column_count( local_statement.get() );

				for( int i = 0; i < column_count; i++ )
					local_columns.insert( std::pair( sqlite3_column_name( local_statement.get(), i ), i ) );

				is_action_statement = ( column_count == 0 );
				number_of_fields = -1;
				columns = std::move( local_columns );
				parameters = std::move( local_parameters );

				statement = std::move( local_statement );

			}
			return;

		default:
			throw SQLiteAccessError( status, sqlite3_errmsg( db_handle ) );
		}
	}

	throw SQLiteAccessError( status, sqlite3_errmsg( db_handle ) );
}

std::vector<std::string> SQLiteCompiledStatement::SQLiteCompiledStatementImpl::get_column_names()
{
	std::vector<std::string> names;
	names.reserve( columns.size() );

	for( const auto& [key, value] : columns )
		names.push_back( key );

	return names;
}

// Parameter manipulation functions
void  SQLiteCompiledStatement::SQLiteCompiledStatementImpl::set_parameter( const std::string &parameter, double buffer )
{
	const int result = sqlite3_bind_double( statement.get(), parameters.at( parameter ), buffer );

	if( result != SQLITE_OK )
		throw SQLiteAccessError( result, sqlite3_errmsg( sqlite3_db_handle(statement.get())) );
}
void  SQLiteCompiledStatement::SQLiteCompiledStatementImpl::set_parameter( const std::string &parameter, int buffer )
{
	const int result = sqlite3_bind_int( statement.get(), parameters.at( parameter ), buffer );

	if( result != SQLITE_OK )
		throw SQLiteAccessError( result, sqlite3_errmsg( sqlite3_db_handle(statement.get())) );
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::set_parameter( const std::string &parameter,
																		 const std::string &buffer )
{
	const int result = sqlite3_bind_text( statement.get(), parameters.at( parameter ), buffer.c_str(), buffer.size(), SQLITE_TRANSIENT );

	if( result != SQLITE_OK )
		throw SQLiteAccessError( result, sqlite3_errmsg( sqlite3_db_handle(statement.get())) );
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::set_parameter( const std::string &parameter, const void *buffer,
																		 int size )
{
	const int result = sqlite3_bind_blob( statement.get(), parameters.at( parameter ), buffer, size, SQLITE_TRANSIENT );

	if( result != SQLITE_OK )
		throw SQLiteAccessError( result, sqlite3_errmsg( sqlite3_db_handle(statement.get())) );
}
void  SQLiteCompiledStatement::SQLiteCompiledStatementImpl::unset_parameters()
{
	const int result = sqlite3_clear_bindings( statement.get() );

	if( result != SQLITE_OK )
		throw SQLiteAccessError( result, sqlite3_errmsg( sqlite3_db_handle(statement.get())) );
}

int SQLiteCompiledStatement::SQLiteCompiledStatementImpl::get_affected_records()
{
	return affected_records;
}

// Navigation functions step and rewind

SQLiteCompiledStatement::StepResult SQLiteCompiledStatement::SQLiteCompiledStatementImpl::step()
{
	int locked_count = 0;
	int status;
	sqlite3 *handle = sqlite3_db_handle( statement.get() );

	affected_records = 0;

	while( locked_count < 3 ) {

		status = sqlite3_step( statement.get() );

		switch( status ) {
		case SQLITE_ROW:
			extract_fields();
			return SQLiteCompiledStatement::StepResult::VALID_RECORD;

		case SQLITE_DONE:
			if( is_action_statement ) {
				affected_records = sqlite3_changes( handle );
				return SQLiteCompiledStatement::StepResult::ACTION_STATEMENT;
			} else
				return SQLiteCompiledStatement::StepResult::END_OF_RECORDS;

		case SQLITE_ERROR:
		case SQLITE_MISUSE: throw SQLiteAccessError( status, sqlite3_errmsg( handle ) );

		case SQLITE_BUSY:
		case SQLITE_LOCKED:
			++locked_count;
			std::this_thread::sleep_for( std::chrono::milliseconds( 5 ) );
			break;

		default: throw SQLiteAccessError( status, sqlite3_errmsg(handle) );
		}
	}

	throw SQLiteAccessError( status, sqlite3_errmsg( handle ) );
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::extract_fields()
{
	if( number_of_fields != -1 )
		return;

	number_of_fields = sqlite3_data_count( statement.get() );

	for( int field_idx = 0; field_idx < number_of_fields; field_idx++ )
		columns.insert( std::pair( sqlite3_column_name( statement.get(), field_idx ), field_idx ) );
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::rewind()
{
	int result = sqlite3_reset( statement.get() );

	if( result != SQLITE_OK )
		throw SQLiteAccessError( result, sqlite3_errmsg( sqlite3_db_handle(statement.get())) );

	affected_records = 0;
	number_of_fields = -1;

	result = sqlite3_clear_bindings( statement.get() );

	if( result != SQLITE_OK )
		throw SQLiteAccessError( result, sqlite3_errmsg( sqlite3_db_handle(statement.get())) );
}

// Field value retrieval functions

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::read( const std::string &column_name, double *buffer )
{
	*buffer = sqlite3_column_double( statement.get(), columns.at( column_name ) );
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::read( const std::string &column_name, int *buffer )
{
	*buffer = sqlite3_column_int( statement.get(), columns.at( column_name ) );
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::read( const std::string &column_name, std::string &buffer )
{
	if( sqlite3_column_type( statement.get(), columns.at( column_name ) ) == SQLITE_NULL )
		buffer = "(NULL)";
	else
		buffer = (char *)sqlite3_column_text( statement.get(), columns.at( column_name ) );
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::read( const std::string &column_name, void *buffer,
																 int size )
{
	std::fill_n( (char *)buffer, size, '\0' );

	if( sqlite3_column_type( statement.get(), columns.at( column_name ) ) != SQLITE_NULL ) {

		char *src = (char *)sqlite3_column_blob(
			statement.get(), columns.at( column_name ) ); // force the result into the desired format

		// protect the buffer from overflowing
		int numBytes;
		if( ( numBytes = sqlite3_column_bytes( statement.get(), columns.at( column_name ) ) ) > size )
			numBytes = size;

		std::copy_n( src, numBytes, (char *)buffer ); // new code
	}
}

unsigned long SQLiteCompiledStatement::SQLiteCompiledStatementImpl::get_insert_id()
{
	return sqlite3_last_insert_rowid( sqlite3_db_handle( statement.get() ) );
}

/**
	@file sqliteaccess.cc	layer 1 access to a sqlite3 database.

	@mainpage
	SQLiteAccess is a toolkit to access SQLite databases. This toolkit
	comprises three main classes, a utility class and a minor class.

	The three main classes are:
	<ul>
	<li>SQLiteConnection. This class encapsulates a link to the database system.</li>
	<li>SQLiteCompiledStatement. An instance of this class is produced by calling SQLiteConnection member function "compile"
	and comprises an executable chunk to do a specific task.</li>
	<li>SQLiteStatement is a base class. You can use this to create classes that assemble SQL code.
		Use the output of the SQLiteStatement::get_sql function to feed to the connection
	</li>
	</ul>

	The utility class is:
	<ul>
	<li>SQLiteAccessError. This is an exception class, thrown by the system.</li>
	</ul>

	The minor class is:
	<ul>
	<li>SQLiteStatementString. This class is both an example of how to derive from SQLiteStatement and
	to be used as a generic tool to create statements.</li>
	</ul>


	<h2>Workflow:</h2>

	<ul>
	<li>Create a database (connection) by instantiating an object of type SQLiteConnection.</li>
	<li>Either
		<ul>
		<li>Create SQLiteStatement derived objects and pass the return value of get_sql()
		to the SQLiteConnection objects compile function, or</li>
		<li>Feed a std:string containing sql code to the compile function.</li>
		</ul>
	<li>Call the step function of the returned SQLiteCompiledStatement to execute.</li>
	</ul>

	<p>There are two types of interaction you would have with a database.
	You eitherAction statements (insert, update and delete type statements)
 */