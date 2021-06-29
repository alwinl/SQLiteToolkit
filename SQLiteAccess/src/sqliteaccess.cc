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

#include "sqliteaccess.h"
#include "dbacces.h"

#include <map>

#include <chrono>
#include <thread>

#include <sqlite3.h>

using namespace std;

/**-------------------------------------------------------------------------------------------------
 * \brief Implementation of executable object
 *
 * Does the actual work. A shared pointer to this object is aggregated in a statement
 * object.
 */
class SQLiteCompiledStatement::SQLiteCompiledStatementImpl
{
public:
	SQLiteCompiledStatementImpl( sqlite3 *db, sqlite3_stmt * stmt );
	virtual ~SQLiteCompiledStatementImpl();

	void set_parameter( string parameter, double buffer );
	void set_parameter( string parameter, int buffer );
	void set_parameter( string parameter, string buffer );
	void set_parameter( string parameter, void * buffer, int size );

	void unset_parameters();

	int step();
	void rewind();

	void read( string column_name, double * buffer );
	void read( string column_name, int * buffer );
	void read( string column_name, string& buffer );
	void read( string column_name, void * buffer, int size );

protected:
	sqlite3*										m_db;
	sqlite3_stmt*									m_stmt;
	bool											m_is_action_statement;
	int 											m_fields;
	map<string,int>									m_column_map;
	map<string,int>									m_parameter_map;
};

//-------------------------------------------------------------------------------------------------
// Constructor/Destructor
//-------------------------------------------------------------------------------------------------
SQLiteCompiledStatement::SQLiteCompiledStatementImpl::SQLiteCompiledStatementImpl(sqlite3 *db, sqlite3_stmt * stmt)
	: m_db(db), m_stmt(stmt), m_is_action_statement(true), m_fields(-1)
{
	/*
	 * A prepared statement can be parametrised. If so, we
	 * can not expect to retrieve any data yet so
	 */
	int parameters;
	int columns;

	if( (parameters = sqlite3_bind_parameter_count( m_stmt )) != 0 ) {
		for( int parameter = 0; parameter < parameters; parameter++ )
			m_parameter_map[ sqlite3_bind_parameter_name( m_stmt, parameter + 1 )] = parameter + 1;	// SQLite's index is 1 based
	/*
	 * Pure actionable statements have a column count of zero.
	 * If it is not a pure actionable statement, map the column names
	 * to column indexes so we can retrieve fields by name
	 */
	} else if( (columns = sqlite3_column_count( m_stmt )) != 0 ) {
		m_is_action_statement = false;
		for( int i = 0; i < columns; i++ )
			m_column_map[ sqlite3_column_name(m_stmt, i) ] = i;
	}
}

SQLiteCompiledStatement::SQLiteCompiledStatementImpl::~SQLiteCompiledStatementImpl()
{
	if( m_stmt )
	    sqlite3_finalize( m_stmt );
}

//-------------------------------------------------------------------------------------------------
// Parameter manipulation functions
//-------------------------------------------------------------------------------------------------
void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::set_parameter(string parameter, double buffer)
{
	sqlite3_bind_double( m_stmt, m_parameter_map[ parameter ], buffer );
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::set_parameter(string parameter, int buffer)
{
	sqlite3_bind_int( m_stmt, m_parameter_map[ parameter ], buffer );
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::set_parameter(string parameter, string buffer)
{
	sqlite3_bind_text( m_stmt, m_parameter_map[ parameter ],
		buffer.c_str(), buffer.size(), SQLITE_TRANSIENT );
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::set_parameter(string parameter, void * buffer, int size)
{
	sqlite3_bind_blob( m_stmt, m_parameter_map[ parameter ], buffer, size, SQLITE_TRANSIENT);
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::unset_parameters()
{
	sqlite3_clear_bindings( m_stmt );
}


//-------------------------------------------------------------------------------------------------
// Navigation functions step and rewind
//-------------------------------------------------------------------------------------------------
int SQLiteCompiledStatement::SQLiteCompiledStatementImpl::step()
{
	bool busy = false;
	int tries = 3;

	do {
		int status = sqlite3_step( m_stmt );

		switch(status) {
		case SQLITE_ROW:
			busy = false;
			break;

		case SQLITE_DONE:
			/* If this is an action query we need to return the count of affected records
			 * If it is a select query we want to return 0 to indicate the end of the record set.
			 */
			return ( ( m_is_action_statement ) ? sqlite3_changes( m_db ) : 0 );

		case SQLITE_ERROR:
		case SQLITE_MISUSE:
			throw DBAccesError( status, sqlite3_errmsg( m_db ));

		case SQLITE_BUSY:
		case SQLITE_LOCKED:
			if( !tries )
				throw DBAccesError( status, sqlite3_errmsg( m_db ));

            this_thread::sleep_for( chrono::milliseconds(5) );
			tries--;
			busy = true;
			break;

		default:
			throw DBAccesError( status, "Unknown status" );
		}

	} while (busy);

	/*
	 * If this is the first time that we retrieved a record
	 * we want to map the columns_names to the indexes so we
	 * can retrieve field data using a column name
	 */
	if( m_fields == -1 ) {

		m_fields = sqlite3_data_count( m_stmt );

		for( int field_idx = 0; field_idx < m_fields; field_idx++ )
			m_column_map[ sqlite3_column_name(m_stmt, field_idx) ] = field_idx;
	}

	return 1;
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::rewind()
{
	sqlite3_reset( m_stmt);
}

//-------------------------------------------------------------------------------------------------
// Field value retrieval functions
//-------------------------------------------------------------------------------------------------
void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::read(string column_name, double * buffer)
{
	*buffer = sqlite3_column_double( m_stmt, m_column_map[ column_name ] );
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::read(string column_name, int * buffer)
{
	*buffer = sqlite3_column_int( m_stmt, m_column_map[ column_name ] );
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::read(string column_name, string& buffer)
{
	int iColumn = m_column_map[ column_name ];

	if( sqlite3_column_type( m_stmt, iColumn ) == SQLITE_NULL )
		buffer = "(NULL)";
	else
		buffer = (char *)sqlite3_column_text( m_stmt, iColumn );
}

void SQLiteCompiledStatement::SQLiteCompiledStatementImpl::read(string column_name, void * buffer, int size)
{
	int numBytes;
//	int numLongs;

	int iColumn = m_column_map[ column_name ];
	char * dst = (char *)buffer;

	if( sqlite3_column_type( m_stmt, iColumn ) != SQLITE_NULL ) {

		char * src = (char *)sqlite3_column_blob( m_stmt, iColumn );		// force the result into the desired format

		// protect the buffer from overflowing
		if( (numBytes = sqlite3_column_bytes( m_stmt, iColumn )) > size )
			numBytes = size;

		// we are copying numBytes over, set the remaining bytes to 0
		size -= numBytes;

		// BUG unaligned bytes not properly copied, dst is not updated to end of dst_ulong
		// besides, do we know if the start of the buffer is address aligned anyway?
#if 0
		// optimise. Copying 4 bytes is much faster then copying 1 byte 4 times
		numLongs = numBytes / sizeof(unsigned long);
		numBytes -= (numLongs * sizeof(unsigned long));

		if( numLongs ) {
			unsigned long * dst_ulong = (unsigned long *)dst;
			unsigned long * src_ulong = (unsigned long *)src;
			while( numLongs-- )
				*(dst_ulong++) = *(src_ulong++);
		}

		// copy unaligned bytes over
#endif
		while( numBytes-- )
			*(dst++) = *(src++);
	}

	// now zero out the rest
	numBytes = size;

	// BUG unaligned bytes not properly set to zero, dst is not updated to end of dst_ulong
#if 0
	// optimise. Zeroing 4 bytes is much faster then zeroing 1 byte 4 times
	numLongs = numBytes / sizeof(unsigned long);
	numBytes -= (numLongs * sizeof(unsigned long));

	if( numLongs ) {
		unsigned long * dst_ulong = (unsigned long *)dst;
		while( numLongs-- )
			*(dst_ulong++) = 0;
	}

	// zero unaligned bytes
#endif // 0
	while( numBytes-- )
		*(dst++) = 0;
}

/**-------------------------------------------------------------------------------------------------
 * \brief Implementation of connection
 *
 * Does the actual work for the connection. A shared pointer to this object is aggregated in a connection
 * object. (pimpl idiom)
 */
class SQLiteConnection::SQLiteConnectionImpl
{
public:
	SQLiteConnectionImpl( string database );
	~SQLiteConnectionImpl();

	SQLCompiledStatement* compile( SQLStatement& query );

	unsigned long get_last_rowid( ) const;

private:
	sqlite3*			db_handle;  ///< Low level handle into the sqlite3 API
};

/**-------------------------------------------------------------------------------------------------
 * \brief Create/open named database
 *
 * The passed URL is the name of the file holding the database. If the file
 * does not exists, this constructor will create the file.
 *
 * Post-condition: an opened and usable database connection
 *
 * \param database string Fully qualified filename URL
 */
SQLiteConnection::SQLiteConnectionImpl::SQLiteConnectionImpl( string database )
{
    if( database.empty() )
	    throw DBAccesError( 0, "Empty database file name" );

    /*  Only in case of an out of memory condition the SQLite API will set the db_handle
        return pointer to zero. However, in this case the API will still return SQLITE_OK.
        Hence, if the API does return an error, we know that the db_handle is set.
    */
	if( sqlite3_open( database.c_str(), &db_handle) ) {
	    DBAccesError e = DBAccesError( sqlite3_errcode( db_handle ), sqlite3_errmsg( db_handle ) );
		sqlite3_close( db_handle );
		throw e;
	}

    /*  In case of an out of memory error the SQLite API has returned SQLITE_OK.
        We now check for the out of memory condition by checking the return pointer.
    */
    if( ! db_handle )
	    throw DBAccesError( 0, "Out of memory" );
}

/**-------------------------------------------------------------------------------------------------
 * \brief Close the database
 *
 * \todo If there are any compiled statements attached to the connection we might
 * have to finalise those statements before closing the connection. Needs more investigation.
 */
SQLiteConnection::SQLiteConnectionImpl::~SQLiteConnectionImpl()
{
	sqlite3_close( db_handle );
}

/**-------------------------------------------------------------------------------------------------
 * \brief Process a statement
 *
 * Transform a string into "bytecode" that the database engine
 * can execute.
 *
 * \param statement SQLiteStatement& Object to extract the SQL string from
 * \return SQLiteCompiledStatement Compiled, executable object
 */
SQLCompiledStatement* SQLiteConnection::SQLiteConnectionImpl::compile( SQLStatement& query )
{
	sqlite3_stmt * stmt;
	string statement = query.get_statement();

	while (1) {
		stmt = NULL;
		int status = sqlite3_prepare( db_handle, statement.c_str(), statement.size(), &stmt, NULL );

		if( (status != SQLITE_OK) || (stmt == NULL) ) {
			switch( status ) {
			case SQLITE_BUSY:
			case SQLITE_LOCKED:
                this_thread::sleep_for( chrono::milliseconds(5) );
				break;
			default:
				throw DBAccesError( sqlite3_errcode( db_handle ), sqlite3_errmsg( db_handle ) );
			}
		} else {
			return new SQLiteCompiledStatement( make_shared<SQLiteCompiledStatement::SQLiteCompiledStatementImpl>( db_handle, stmt ) );
		}
	}
}

/**-------------------------------------------------------------------------------------------------
 * \brief Get the id of the last insert
 *
 * \return unsigned long The id of the inserted row
 */
unsigned long SQLiteConnection::SQLiteConnectionImpl::get_last_rowid( ) const
{
    return sqlite3_last_insert_rowid( db_handle );
}


///-------------------------------------------------------------------------------------------------
/// SQLiteCompiledStatement
/// -----------------------
///
/// To provide insulation from implementation details I use the pimpl idiom to shield the client
/// code of the sqlite3 header.
/// Thus the SQLiteCompiledStatement is nothing but a dispatcher class to similar named
/// SQLiteCompiledStatementImpl methods.
/// The SQLiteCompiledStatement class represents a by SQLite prepared statement.
/// If this is a non-parametrised statement it can be executed as is by using the provided
/// step function.
/// The parameters can be supplied through the various set_parameter functions.
/// Once the statement is executed (at least once) use the read functions to get the values
/// of individual fields.
///

SQLiteCompiledStatement::SQLiteCompiledStatement( shared_ptr<SQLiteCompiledStatementImpl> pimpl_init ) : SQLCompiledStatement(), pimpl(pimpl_init)
{
    if( !pimpl )
		throw DBAccesError( -1, "Invalid pointer" );
}

SQLiteCompiledStatement::~SQLiteCompiledStatement() { }

void SQLiteCompiledStatement::set_parameter( std::string parameter, double buffer ) { pimpl->set_parameter( parameter, buffer ); }
void SQLiteCompiledStatement::set_parameter( std::string parameter, int buffer ) { pimpl->set_parameter( parameter, buffer ); }
void SQLiteCompiledStatement::set_parameter( std::string parameter, string buffer ) { pimpl->set_parameter( parameter, buffer ); }
void SQLiteCompiledStatement::set_parameter( std::string parameter, void * buffer, int size ) { pimpl->set_parameter( parameter, buffer, size); }

void SQLiteCompiledStatement::unset_parameters() { pimpl->unset_parameters(); };

int SQLiteCompiledStatement::step() { return pimpl->step(); }
void SQLiteCompiledStatement::rewind() { pimpl->rewind(); };

void SQLiteCompiledStatement::read( std::string column_name, double * buffer ) { pimpl->read( column_name, buffer ); }
void SQLiteCompiledStatement::read( std::string column_name, int * buffer ) { pimpl->read( column_name, buffer ); }
void SQLiteCompiledStatement::read( std::string column_name, string& buffer ) { pimpl->read( column_name, buffer ); }
void SQLiteCompiledStatement::read( std::string column_name, void * buffer, int size ) { pimpl->read( column_name, buffer, size ); }


/**-------------------------------------------------------------------------------------------------
 * \brief Create/open named database
 *
 * The passed URL is the name of the file holding the database. If the file
 * does not exists, this constructor will create the file.
 *
 * Post-condition: an opened and usable database connection
 *
 * \param database string Fully qualified filename URL
 */
SQLiteConnection::SQLiteConnection( std::string database ) : DBConnection()
{
    pimpl = make_shared<SQLiteConnectionImpl>( database );
}

SQLiteConnection::~SQLiteConnection() { }

SQLCompiledStatement* SQLiteConnection::compile( SQLStatement& statement ) { return pimpl->compile( statement ); }

unsigned long SQLiteConnection::getLastOID() { return pimpl->get_last_rowid(); }


