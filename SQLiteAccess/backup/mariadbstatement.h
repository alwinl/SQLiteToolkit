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

#ifndef MARIADBACCESS_H_INCLUDED
#define MARIADBACCESS_H_INCLUDED

#include <string>
#include <memory>

#include "dbacces.h"

struct st_mysql;
typedef st_mysql MYSQL;

struct st_mysql_stmt;
typedef struct st_mysql_stmt MYSQL_STMT;


class MariaDBStatement : public DBStatement
{
public:
	virtual ~MariaDBStatement() {};

	virtual void set_parameter( std::string parameter, double buffer );
	virtual void set_parameter( std::string parameter, int buffer );
	virtual void set_parameter( std::string parameter, std::string buffer );
	virtual void set_parameter( std::string parameter, void * buffer, int size );

	virtual void unset_parameters();

	virtual int step();
	virtual void rewind();

	virtual void read( std::string column_name, double * buffer );
	virtual void read( std::string column_name, int * buffer );
	virtual void read( std::string column_name, std::string& buffer );
	virtual void read( std::string column_name, void * buffer, int size );

private:
	class MariaDBStatementImpl;
	std::shared_ptr<MariaDBStatementImpl> pimpl;

	/* MariaDBConnection is the only class allowed to create compiled statements
	 * So declare the constructor private and make MariaDBConnection it's one and only friend
	 */
	MariaDBStatement( MYSQL * db_handle, std::string statement  );
	friend class MariaDBConnection;
};

#endif
