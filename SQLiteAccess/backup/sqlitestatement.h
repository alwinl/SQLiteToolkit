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

#ifndef SQLITEACCESS_H_INCLUDED
#define SQLITEACCESS_H_INCLUDED

#include <string>
#include <memory>

class SQLiteCompiledStatement;

class SQLiteConnection
{
public:
	SQLiteConnection( std::string url );
	virtual ~SQLiteConnection();

	SQLiteCompiledStatement* compile( SQLiteStatement& statement );
	unsigned long getLastOID();

private:
	class SQLiteConnectionImpl;
	std::shared_ptr<SQLiteConnectionImpl> pimpl;
};

struct sqlite3;
struct sqlite3_stmt;

/** \brief Executable object
 *
 * A compiled statement is a kind of byte-code object which can be fed
 * to the database for execution.
 */
class SQLiteCompiledStatement
{
public:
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

private:
	class SQLiteStatementImpl;
	std::shared_ptr<SQLiteStatementImpl> pimpl;

	/* SQLiteConnection is the only class allowed to create compiled statements
	 * So declare the constructor private and make SQLiteConnection it's one and only friend
	 */
	SQLiteCompiledStatement( sqlite3* db_handle, sqlite3_stmt* statement );
	friend class SQLiteConnection;
};

/** \brief Base class for SQL statement construction
 *
 * Implement sub classes of this to create SQL strings. Reimplement
 * the to_string function and return the SQL string you want to
 * send to the database.
 *
 * Feed an object of your derived class to the "compile" method
 * of the DBConnection class.
 *
 * The statement terminator (;) is automatically added.
 */
class SQLiteStatement
{
public:
	virtual ~SQLiteStatement() {};

	std::string get_statement() const { return to_string() + ";"; }

	operator std::string() const { return to_string(); }

protected:
	SQLiteStatement() {};

	virtual std::string to_string() const = 0;
};

/** \brief Simplest statement construction possible
 *
 * This class is both an example of how to derive from SQLiteStatement
 * and to be used as a generic tool to create statements.
 *
 * Use the constructors string parameter to define the SQL string
 */
class SQLiteStatementString : public SQLiteStatement
{
public:
	SQLiteStatementString( std::string init ) : statement( init) {};
	virtual ~SQLiteStatementString() {};

private:
	std::string statement;

	virtual std::string to_string() const { return statement; };
};

#endif
