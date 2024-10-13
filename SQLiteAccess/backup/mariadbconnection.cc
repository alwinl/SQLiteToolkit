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

#include "mariadbconnection.h"

#include "mariadbstatement.h"

#include <mysql.h>

//-----------------------------------------------------------------------------------------------------
class MariaDBConnection::MariaDBConnectionImpl
{
public:
	MariaDBConnectionImpl( struct ConnectionData& conn_data, unsigned long flags, const char * unix_socket );
	~MariaDBConnectionImpl();

	DBStatement* compile( SQLStatement& query );
	unsigned long getLastOID();

private:
	MYSQL * db_handle;
};

MariaDBConnection::MariaDBConnection( struct ConnectionData& conn_data, unsigned long flags, const char * unix_socket ) : DBConnection()
    { pimpl = std::make_shared<MariaDBConnectionImpl>( conn_data, flags, unix_socket ); }

MariaDBConnection::MariaDBConnectionImpl::MariaDBConnectionImpl( struct ConnectionData& conn_data, unsigned long flags, const char * unix_socket )
{
	db_handle = mysql_init( nullptr );

	if( db_handle == nullptr )
		throw DBAccesError( -1, "MariaDBConnection: Cannot allocate mysql object");

	if( mysql_real_connect( db_handle, conn_data.host.c_str(), conn_data.user.c_str(), conn_data.passwd.c_str(),
									conn_data.db.c_str(), conn_data.port, unix_socket, flags ) == nullptr ) {
		DBAccesError e = DBAccesError( mysql_errno(db_handle), mysql_error(db_handle) );
		mysql_close( db_handle);
		throw e;
	}

	if( mysql_select_db( db_handle, conn_data.db.c_str() ) ) {
		DBAccesError e = DBAccesError( mysql_errno(db_handle), mysql_error(db_handle) );
		mysql_close( db_handle);
		throw e;
    }
}

MariaDBConnection::~MariaDBConnection() {}

MariaDBConnection::MariaDBConnectionImpl::~MariaDBConnectionImpl()
{
    mysql_close( db_handle);
}

DBStatement* MariaDBConnection::compile( SQLStatement& query ) { return pimpl->compile( query ); };

DBStatement* MariaDBConnection::MariaDBConnectionImpl::compile( SQLStatement& query )
{
	//MYSQL_STMT * stmt;
	//std::string statement = query.get_statement();

	return new MariaDBStatement( db_handle, query.get_statement() );
}

unsigned long MariaDBConnection::getLastOID() { return pimpl->getLastOID(); }

unsigned long MariaDBConnection::MariaDBConnectionImpl::getLastOID()
{
    return (unsigned long) mysql_insert_id( db_handle );
}



