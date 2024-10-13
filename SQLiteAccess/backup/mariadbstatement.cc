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

#include "mariadbstatement.h"
#include "dbacces.h"

#include <string>
#include <map>

#include <mysql.h>

//-----------------------------------------------------------------------------------------------------

class MariaDBStatement::MariaDBStatementImpl
{
public:
	MariaDBStatementImpl( MYSQL * db_handle, std::string statement );
	~MariaDBStatementImpl();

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
	MYSQL * db_handle;
	MYSQL_STMT * statement_handle;
	//std::string statement;
	bool is_action_statement;
	bool executed;
	int number_of_fields;
	std::map<std::string,int> columns;
	std::map<std::string,int> m_parameter_map;

	MYSQL_BIND * m_parameters;
	MYSQL_BIND * m_field_data;
	//MYSQL_RES * result_set;
	//MYSQL_ROW row;
};

//-----------------------------------------------------------------------------------------------------

MariaDBStatement::MariaDBStatement( MYSQL * db_handle, std::string statement ) : DBStatement()
{
    pimpl = std::make_shared<MariaDBStatement::MariaDBStatementImpl>( db_handle, statement );
    if( !pimpl )
		throw DBAccesError( -1, "Invalid pointer" );
}

//-----------------------------------------------------------------------------------------------------
MariaDBStatement::MariaDBStatementImpl::MariaDBStatementImpl( MYSQL * db_handle, std::string statement )
{
    this->db_handle = db_handle;
    //this->statement = statement;

    is_action_statement = true;
    number_of_fields = -1;
	m_parameters = nullptr;
	m_field_data = nullptr;
	executed = false;

	statement_handle = mysql_stmt_init( db_handle );
	if( !statement_handle )
		throw DBAccesError( mysql_errno(db_handle), mysql_error(db_handle) );

	if( mysql_stmt_prepare( statement_handle, statement.c_str(), statement.size() ) != 0 )
		throw DBAccesError( mysql_stmt_errno(statement_handle), mysql_stmt_error(statement_handle) );

#if 0
	int parameters;
	int columns;

	if( (parameters = mysql_stmt_param_count( statement )) != 0 ) {

		m_parameters = new MYSQL_BIND[parameters]{};

		//for( int parameter = 0; parameter < parameters; parameter++ )
		//	m_parameter_map[ sqlite3_bind_parameter_name( m_stmt, parameter + 1 )] = parameter + 1;	// SQLite's index is 1 based

		mysql_stmt_bind_param( statement, m_parameters);
	}

	/*
	 * Pure actionable statements have a column count of zero.
	 * for statements that return a result set, prepare a data transfer area
	 */
	if( (columns = mysql_stmt_field_count( statement )) != 0 ) {

		is_action_statement = false;
		m_field_data = new MYSQL_BIND[columns]{};

		mysql_stmt_bind_result( statement, m_field_data );

		MYSQL_RES * metaData = mysql_stmt_result_metadata( statement );
		MYSQL_FIELD * fields = mysql_fetch_fields(metaData);

		for( int i = 0; i < columns; i++ ) {
			columns[ fields[i].name ] = i;

			m_field_data[i].buffer_type = fields[i].type;
		}

		mysql_free_result(metaData);
	}
#endif // 0
}

MariaDBStatement::MariaDBStatementImpl::~MariaDBStatementImpl()
{
	mysql_stmt_close( statement_handle );

	delete [] m_parameters;
	delete [] m_field_data;
}

void MariaDBStatement::set_parameter( std::string parameter, double buffer ) { pimpl->set_parameter( parameter, buffer ); }

void MariaDBStatement::MariaDBStatementImpl::set_parameter( std::string parameter, double buffer )
{
}

void MariaDBStatement::set_parameter( std::string parameter, int buffer ) { pimpl->set_parameter( parameter, buffer ); }

void MariaDBStatement::MariaDBStatementImpl::set_parameter( std::string parameter, int buffer )
{
}

void MariaDBStatement::set_parameter( std::string parameter, std::string buffer ) { pimpl->set_parameter( parameter, buffer ); }

void MariaDBStatement::MariaDBStatementImpl::set_parameter( std::string parameter, std::string buffer )
{
}

void MariaDBStatement::set_parameter( std::string parameter, void * buffer, int size ) { pimpl->set_parameter( parameter, buffer, size ); }

void MariaDBStatement::MariaDBStatementImpl::set_parameter( std::string parameter, void * buffer, int size )
{
}





void MariaDBStatement::unset_parameters() { pimpl->unset_parameters(); }

void MariaDBStatement::MariaDBStatementImpl::unset_parameters()
{
}


int MariaDBStatement::step() { return pimpl->step(); }

int MariaDBStatement::MariaDBStatementImpl::step()
{
    if( ! executed ) {

        if( mysql_stmt_execute( statement_handle ) != 0 )
			throw DBAccesError( mysql_stmt_errno(statement_handle), mysql_stmt_error(statement_handle));

        executed = true;

        if( is_action_statement ) {
            int affected_records = mysql_stmt_affected_rows( statement_handle );
            return affected_records;
        }

        // fall through
    }

    int status = mysql_stmt_fetch(statement_handle);
    if( (status == 1) || (status == MYSQL_NO_DATA) )
        return 0;


    int lock_count = 0;
	//int tries = 3;

	while( lock_count < 3 ) {

        int status = mysql_stmt_execute( statement_handle );

        if( status != 0 )
			throw DBAccesError( mysql_stmt_errno(statement_handle), mysql_stmt_error(statement_handle));

        if( is_action_statement ) {
            int affected_records = mysql_stmt_affected_rows( statement_handle );
            return affected_records;
        }


	}

	throw DBAccesError( mysql_stmt_errno( statement_handle ), mysql_stmt_error( statement_handle ) );

/*
	if( !result_set )
		return (int)mysql_affected_rows( db_handle );

	row = mysql_fetch_row( result_set );

	return ( row == NULL ) ? 0 : 1;
*/
}

void MariaDBStatement::rewind() { pimpl->rewind(); }

void MariaDBStatement::MariaDBStatementImpl::rewind()
{
}


void MariaDBStatement::read( std::string column_name, double * buffer ) { pimpl->read( column_name, buffer ); }

void MariaDBStatement::MariaDBStatementImpl::read( std::string column_name, double * buffer )
{
	//MYSQL_BIND * data = m_field_data[ m_column_map[ column_name ] ];

	//data->
	//*buffer = std::atof( row[ m_column_map[ column_name ] ] );
}

void MariaDBStatement::read( std::string column_name, int * buffer ) { pimpl->read( column_name, buffer ); }

void MariaDBStatement::MariaDBStatementImpl::read( std::string column_name, int * buffer )
{
	//*buffer = std::atoi( row[ m_column_map[ column_name ] ] );
}

void MariaDBStatement::read( std::string column_name, std::string& buffer ) { pimpl->read( column_name, buffer ); }

void MariaDBStatement::MariaDBStatementImpl::read( std::string column_name, std::string& buffer )
{
	//buffer = std::string( row[ m_column_map[ column_name ] ] );
}

void MariaDBStatement::read( std::string column_name, void * buffer, int size ) { pimpl->read( column_name, buffer, size ); }

void MariaDBStatement::MariaDBStatementImpl::read( std::string column_name, void * buffer, int size )
{
}



