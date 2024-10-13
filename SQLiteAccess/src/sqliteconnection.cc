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
 *
 *
 */

#include "sqliteaccess.h"

#include <chrono>
#include <thread>

#include <sqlite3.h>

class SQLiteConnection::SQLiteConnectionImpl
{
public:
	SQLiteConnectionImpl( std::string url );
	~SQLiteConnectionImpl();

	void connect();
	void disconnect();

	SQLiteCompiledStatement* compile( SQLiteStatement& query );

private:
    std::string url;
	sqlite3* db_handle;
	bool is_connected = false;
};

/**--------------------------------------------------------------------------*/

SQLiteConnection::SQLiteConnection( std::string url ) { pimpl = std::make_shared<SQLiteConnectionImpl>( url ); }

SQLiteConnection::SQLiteConnectionImpl::SQLiteConnectionImpl( std::string url )
{
    if( url.empty() )
	    throw SQLiteAccessError( 0, "Empty database file name" );

    this->url = url;

    connect();
}

/** \todo If there are any compiled statements attached to the connection we might
 * have to finalise those statements before closing the connection. Needs more investigation.
 */
SQLiteConnection::~SQLiteConnection() { }

SQLiteConnection::SQLiteConnectionImpl::~SQLiteConnectionImpl()
{
    disconnect();
}

void SQLiteConnection::connect() { pimpl->connect(); }

void SQLiteConnection::SQLiteConnectionImpl::connect()
{
    if( is_connected )
        return;

    if( sqlite3_open( url.c_str(), &db_handle) ) {
        SQLiteAccessError e = SQLiteAccessError( sqlite3_errcode( db_handle ), sqlite3_errmsg( db_handle ) );
        sqlite3_close( db_handle );
        throw e;
    }

    /*  Inconsistency in the SQLite API:
        In case of an out of memory error the SQLite API returns 0 (SQLITE_OK).
        So we have to check explicitly for the out of memory condition by checking the return pointer.
    */
    if( ! db_handle )
	    throw SQLiteAccessError( 0, "Out of memory" );

    is_connected = true;
}

void SQLiteConnection::disconnect() { pimpl->disconnect(); }

void SQLiteConnection::SQLiteConnectionImpl::disconnect()
{
    if( is_connected ) {

        sqlite3_stmt * curr_statement = sqlite3_next_stmt( db_handle, nullptr );

        while( curr_statement ) {

            sqlite3_finalize( curr_statement );

            curr_statement = sqlite3_next_stmt( db_handle, curr_statement );
        }

        if( sqlite3_close( db_handle ) == SQLITE_OK )
            is_connected = false;
    }
}

/** \todo We might want to capture all created SQLIteCompiledStatements in a vector so we
 *  can process them on the deletion of a connection
 */
SQLiteCompiledStatement* SQLiteConnection::compile( SQLiteStatement& statement ) { return pimpl->compile( statement ); }

SQLiteCompiledStatement* SQLiteConnection::SQLiteConnectionImpl::compile( SQLiteStatement& query )
{
    return new SQLiteCompiledStatement( db_handle, query.get_statement() );
}
