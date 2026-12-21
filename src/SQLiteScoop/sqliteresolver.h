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

#ifndef SQLITERESOLVER_H
#define SQLITERESOLVER_H

#include <string>

class SQLiteCompiledStatement;

class InsertStatement;
class SelectStatement;
// class SimpleSelectStatement;
class UpdateStatement;
class DeleteStatement;

class CreateTableStatement;

/**
 * In order to store objects (classes) in a database, each field of that object must be stored in the database.
 * The simplest mapping is to represent an object as one record in the database with each database
 * field representing one attribute of that object.
 *
 * This is not a problem for primitive data types. For more sophisticated types or complete data structures
 * the solution is to decompose the data to types we can store and build reconstruction code.
 *
 * The class SQLiteResolver is a base class to create a mapping for a type to database storage.
 * It consists mainly of pure virtual functions which the actual mappers need to implement
 *
 * Basic functionality includes being able to insert/update and retrieve the data
 * A little more sophisticated would be delete checking functionality. Theoretically deletion is
 * done on a record level, however we could ask the resolvers if it is alright to delete this record.
 * If the resolver represents a more sophisticated type, it could be that the resolver initiates changes
 * in other tables or databases, for instance update foreign keys, do cascading deletes etc.
 * The delete and insert/update functionality has natural linkage.
 */
class SQLiteResolver
{
public:
    SQLiteResolver( std::string a_column_name )	: column_name(a_column_name) {};
    virtual ~SQLiteResolver() {};

    virtual int write( CreateTableStatement& statement ) = 0;

    virtual int write( InsertStatement& statement ) = 0;
    virtual int write( SelectStatement& statement ) = 0;
    // virtual int write( SimpleSelectStatement& statement ) = 0;
    virtual int write( UpdateStatement& statement ) = 0;
    virtual int write( DeleteStatement& statement ) = 0;

    virtual int read( SQLiteCompiledStatement* cursor ) = 0;

protected:
	std::string column_name;
};

class SQLiteIntResolver : public SQLiteResolver
{
public:
	SQLiteIntResolver( std::string column_name, int * a_value  )
		: SQLiteResolver( column_name ), value(a_value) {};

    virtual int write( CreateTableStatement& statement );

    virtual int write( InsertStatement& statement );
    virtual int write( SelectStatement& statement );
    // virtual int write( SimpleSelectStatement& statement );
    virtual int write( UpdateStatement& statement );
    virtual int write( DeleteStatement& statement );

    virtual int read( SQLiteCompiledStatement* cursor );

protected:
	int * value;
};

class SQLiteStringResolver : public SQLiteResolver
{
public:
	SQLiteStringResolver( std::string column_name, std::string * a_value )
		: SQLiteResolver( column_name ), value(a_value) {};

    virtual int write( CreateTableStatement& statement );

    virtual int write( InsertStatement& statement );
    virtual int write( SelectStatement& statement );
    // virtual int write( SimpleSelectStatement& statement );
    virtual int write( UpdateStatement& statement );
    virtual int write( DeleteStatement& statement );

    virtual int read( SQLiteCompiledStatement* cursor );

protected:
	std::string * value;
};

#endif // SQLITERESOLVER_H
