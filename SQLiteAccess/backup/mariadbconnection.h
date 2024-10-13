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

#ifndef MARIADBCONNECTION_H_INCLUDED
#define MARIADBCONNECTION_H_INCLUDED

#include <string>
#include <memory>

#include "dbacces.h"

class MariaDBConnection : public DBConnection
{
public:
	struct ConnectionData {
		std::string host;
		std::string user;
		std::string passwd;
		std::string db;
		unsigned int port;
	};

    MariaDBConnection( struct ConnectionData& conn_data, unsigned long flags = 0, const char * unix_socket = nullptr );
    virtual ~MariaDBConnection();

	DBStatement* compile( SQLStatement& query );
	virtual unsigned long getLastOID();

private:
	class MariaDBConnectionImpl;
	std::shared_ptr<MariaDBConnectionImpl> pimpl;
};

#endif
