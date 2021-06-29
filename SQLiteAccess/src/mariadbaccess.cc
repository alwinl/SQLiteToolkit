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

#include "mariadbaccess.h"
#include "dbacces.h"

#include <string>

#include <mysql.h>


//-----------------------------------------------------------------------------------------------------

class MariaDBCompiledStatement::MariaDBCompiledStatementImpl
{
public:
	MariaDBCompiledStatementImpl( );
	~MariaDBCompiledStatementImpl();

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

};

MariaDBCompiledStatement::MariaDBCompiledStatementImpl::MariaDBCompiledStatementImpl( ) {}
MariaDBCompiledStatement::MariaDBCompiledStatementImpl::~MariaDBCompiledStatementImpl() {}

void MariaDBCompiledStatement::MariaDBCompiledStatementImpl::set_parameter( std::string parameter, double buffer ) {}
void MariaDBCompiledStatement::MariaDBCompiledStatementImpl::set_parameter( std::string parameter, int buffer ) {}
void MariaDBCompiledStatement::MariaDBCompiledStatementImpl::set_parameter( std::string parameter, std::string buffer ) {}
void MariaDBCompiledStatement::MariaDBCompiledStatementImpl::set_parameter( std::string parameter, void * buffer, int size ) {}

void MariaDBCompiledStatement::MariaDBCompiledStatementImpl::unset_parameters() {}

int MariaDBCompiledStatement::MariaDBCompiledStatementImpl::step() { return 0; }
void MariaDBCompiledStatement::MariaDBCompiledStatementImpl::rewind() {}

void MariaDBCompiledStatement::MariaDBCompiledStatementImpl::read( std::string column_name, double * buffer ) {}
void MariaDBCompiledStatement::MariaDBCompiledStatementImpl::read( std::string column_name, int * buffer ) {}
void MariaDBCompiledStatement::MariaDBCompiledStatementImpl::read( std::string column_name, std::string& buffer ) {}
void MariaDBCompiledStatement::MariaDBCompiledStatementImpl::read( std::string column_name, void * buffer, int size ) {}

//-----------------------------------------------------------------------------------------------------
class MariaDBConnection::MariaDBConnectionImpl
{
public:
	MariaDBConnectionImpl( struct ConnectionData& conn_data, unsigned long flags, const char * unix_socket );
	~MariaDBConnectionImpl() { mysql_close( db_handle); };

	SQLCompiledStatement* compile( SQLStatement& query );
	unsigned long getLastOID() { return (unsigned long) mysql_insert_id( db_handle ); };

private:
	MYSQL * db_handle;
};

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
}

SQLCompiledStatement* MariaDBConnection::MariaDBConnectionImpl::compile( SQLStatement& query )
{
	std::string statement = query.get_statement();

	return new MariaDBCompiledStatement( std::make_shared<MariaDBCompiledStatement::MariaDBCompiledStatementImpl>() );
}

//-----------------------------------------------------------------------------------------------------

MariaDBCompiledStatement::MariaDBCompiledStatement( std::shared_ptr<MariaDBCompiledStatementImpl> pimpl_init ) : SQLCompiledStatement(), pimpl(pimpl_init)
{
    if( !pimpl )
		throw DBAccesError( -1, "Invalid pointer" );
}

void MariaDBCompiledStatement::set_parameter( std::string parameter, double buffer ) { pimpl->set_parameter( parameter, buffer ); }
void MariaDBCompiledStatement::set_parameter( std::string parameter, int buffer ) { pimpl->set_parameter( parameter, buffer ); }
void MariaDBCompiledStatement::set_parameter( std::string parameter, std::string buffer ) { pimpl->set_parameter( parameter, buffer ); }
void MariaDBCompiledStatement::set_parameter( std::string parameter, void * buffer, int size ) { pimpl->set_parameter( parameter, buffer, size ); }

void MariaDBCompiledStatement::unset_parameters() { pimpl->unset_parameters(); }

int MariaDBCompiledStatement::step() { return pimpl->step(); }
void MariaDBCompiledStatement::rewind() { pimpl->rewind(); }

void MariaDBCompiledStatement::read( std::string column_name, double * buffer ) { pimpl->read( column_name, buffer ); }
void MariaDBCompiledStatement::read( std::string column_name, int * buffer ) { pimpl->read( column_name, buffer ); }
void MariaDBCompiledStatement::read( std::string column_name, std::string& buffer ) { pimpl->read( column_name, buffer ); }
void MariaDBCompiledStatement::read( std::string column_name, void * buffer, int size ) { pimpl->read( column_name, buffer, size ); }

//-----------------------------------------------------------------------------------------------------

MariaDBConnection::MariaDBConnection( struct ConnectionData& conn_data, unsigned long flags, const char * unix_socket ) : DBConnection()
{
    pimpl = std::make_shared<MariaDBConnectionImpl>( conn_data, flags, unix_socket );
}

SQLCompiledStatement* MariaDBConnection::compile( SQLStatement& query ) { return pimpl->compile( query ); };

unsigned long MariaDBConnection::getLastOID() { return pimpl->getLastOID(); }

//-----------------------------------------------------------------------------------------------------
