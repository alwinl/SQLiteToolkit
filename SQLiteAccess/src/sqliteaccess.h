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

/**
    @file sqliteaccess.h
 */

#ifndef SQLITEACCESS_H
#define SQLITEACCESS_H

/**
 * @file sqliteaccess.h Layer 1: database access layer
 *
 * <p>whatwasithinking entry:</p>
 * Using pimpl's in SQLiteCompiledStatement and SQLiteConnection for three reasons:
 * 1. It encapsulates sqlite3 objects so I do not need to include the sqlite3.h file in this header.
 * 2. Makes the objects cheap to copy so clients don't have to worry about coping costs
 * 3. Enables me to use shared_ptrs which does the following:
 * 	1. simplifies resource management (no delete nessesary)
 * 	2. pimpl is reference counted, thus the default copy constructors and assignment operators of classes
 * 	   SQLiteCompiledStatement and SQLiteConnection are perfectly adequate.
 *
 * So clients can store complete SQLiteCompiledStatement and SQLiteConnection objects, use temporaries and assign to
 * their hearts content without any resource management or bloat worries.
 * The only (theoretical) concern would be efficiency because of an extra level of indirection.
 */

#include <string>
#include <memory>

#include "dbacces.h"

/** \brief Executable object
 *
 * A compiled statement is a kind of byte-code object which can be fed
 * to the database for execution.
 *
 * Note: destructor is public and non-virtual. This is a terminal class.
 */
class SQLiteCompiledStatement : public SQLCompiledStatement
{
public:
	virtual ~SQLiteCompiledStatement();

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
	/* SQLiteConnection is the only class allowed to create compiled statements
	 * So declare the constructor private and make SQLiteConnection it's one and only friend
	 */
	class SQLiteCompiledStatementImpl;
	SQLiteCompiledStatement( std::shared_ptr<SQLiteCompiledStatementImpl> pimpl_init );

	friend class SQLiteConnection;

	std::shared_ptr<SQLiteCompiledStatementImpl> pimpl;
};

#if 0
/** \brief Base class for SQLite SQL statement construction
 *
 * Implement sub classes of this to create SQL strings. Reimplement
 * the to_string function and return the SQL string you want to
 * send to the database.
 *
 * Feed an object of your derived class to the "compile" method
 * of the SQLiteConnection class.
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
#endif // 0

/** \brief Encapsulation of a SQLite3 database.
 *
 */
class SQLiteConnection : public DBConnection
{
public:
	SQLiteConnection( std::string database );
	virtual ~SQLiteConnection();

	SQLCompiledStatement* compile( SQLStatement& query );
	//SQLiteCompiledStatement compile( SQLiteStatement& query );

	unsigned long getLastOID();	/**< returns row id of last inserted row */

private:
	class SQLiteConnectionImpl;
	std::shared_ptr<SQLiteConnectionImpl> pimpl;
};

#if 0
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
	virtual ~SQLiteStatementString(){};

private:
	std::string statement;

	virtual std::string to_string() const { return statement; };
};
#endif // 0

#endif
