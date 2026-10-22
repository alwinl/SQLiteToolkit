/*
 * Copyright 2017 Alwin Leerling <dna.leerling@gmail.com>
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

/**
 *  @file sqlitedefinition.cpp implementation of the DDF classes
 *
 *
 *	Implements:
 *		ForeignKeyClause
 *		ColumnDef
 *
 *		CreateTableStatement
 *		CreateIndexStatement
 *		CreateViewStatement
 *		CreateTriggerStatement
 *
 *		DropStatement
 ******************************************************************/

#include "SQLiteBuilder.h"	 // own header

#include <numeric>

using namespace std;

/**

	data-definition-statement ::= create-table-statement | create-index-statement | create-view-statement |
									create-trigger-statement | drop-statement

 	create-table-statement ::= CREATE [TEMP | TEMPORARY] TABLE [IF NOT EXISTS] [database-name .] table-name
									( column-def [, column-def]* [, table-constraint]* ) [ WITHOUT ROWID ] |
									AS select-statement

	create-index-statement ::= CREATE [UNIQUE] INDEX [IF NOT EXIST] [database-name .] index-name ON table-name
									( indexed-column [, indexed-column]* )

	create-view-statement ::= CREATE [TEMP | TEMPORARY] VIEW [IF NOT EXISTS] [database-name .] view-name AS select-statement

	create-trigger-statement ::= CREATE [TEMP | TEMPORARY] TRIGGER [IF NOT EXISTS] [database-name .] trigger-name [ BEFORE | AFTER | INSTEAD OF ]
					{ DELETE | INSERT | UPDATE OF column-name [, column-name]* } ON table-name [FOR EACH ROW] [WHEN expr]
					BEGIN
						insert-statement | delete-statement | select-statement | update-statement ;
						[insert-statement | delete-statement | select-statement | update-statement ;]*
					END

	drop-statement ::= DROP ( TABLE | INDEX | TRIGGER | VIEW ) [IF EXISTS] [database-name .] object-name

	column-def := column-name [type-name [ (number) | (number , number) ] ] [column-constraint]*

	table-constraint ::= [ CONSTRAINT name ]
						   {
								PRIMARY KEY ( indexed-column [, indexed-column]* ) [ conflict-clause ] |
								UNIQUE ( indexed-column [, indexed-column]* ) [ conflict-clause ]      |
								CHECK ( expr )                                                     |
								FOREIGN KEY ( column-name [, column-name]* ) foreign-key-clause
						   }

	indexed-column ::= column-name [ COLLATE collation-name ] [ASC | DESC]


	column-constraint ::= [CONSTRAINT name]
						   {
								PRIMARY KEY [ASC | DESC ] conflict-clause [AUTOINCREMENT] |
								NOT NULL conflict-clause                                  |
								UNIQUE conflict-clause                                    |
								CHECK ( expr )                                            |
								DEFAULT { signed-number | literal-value | ( expr )        |
								foreign-key-clause
						   }

	conflict-clause ::= ON CONFLICT { ROLLBACK, ABORT, FAIL, IGNORE, REPLACE }

	foreign-key-clause ::= REFERENCES foreign-table-name [ ( column-name [, column-name]* )
							[ {
								ON { DELETE | UPDATE } { SET { NULL | DEFAULT } | CASCADE | RESTRICT | NO ACTION } |
								[NOT] DEFERRABLE [ INITIALLY { DEFERRED | IMMEDIATE }
							} ]
*/

/** class ForeignKeyClause */
ForeignKeyClause::ForeignKeyClause()
{}

std::string ForeignKeyClause::to_sql()
{
	return "";
}

/** Represents a column to be added in a new table
*/
ColumnDef::ColumnDef(std::string name, std::string type, int fieldSize) : m_name( name ), m_field_size( fieldSize )
{
	m_type_names.push_back( type );
}

std::string ColumnDef::getConstraintName(std::string constraint_name)
{
	return constraint_name.empty() ? "" : ("constraint " + constraint_name + " ");
}

ColumnDef& ColumnDef::addCheckConstraint(Expression checkExpr, std::string constraintName)
{
	m_constraints.push_back( getConstraintName(constraintName) + "check ( " + checkExpr.to_sql() + " )" );
	return *this;
}

ColumnDef& ColumnDef::addCollateConstraint(std::string collationName, std::string constraintName)
{
	m_constraints.push_back( getConstraintName(constraintName) + "collate " + collationName );
	return *this;
}

ColumnDef& ColumnDef::addDefaultConstraint(double arg, std::string constraintName)
{
	m_constraints.push_back( getConstraintName(constraintName) + "default " + std::to_string( arg ) );
	return *this;
}

ColumnDef& ColumnDef::addDefaultConstraint(Expression arg, std::string constraintName)
{
	m_constraints.push_back( getConstraintName(constraintName) + "default " + arg.to_sql() );
	return *this;
}

ColumnDef& ColumnDef::addDefaultConstraint(int arg, std::string constraintName)
{
	m_constraints.push_back( getConstraintName(constraintName) + "default " + std::to_string( arg ) );
	return *this;
}

ColumnDef& ColumnDef::addForeignConstraint(ForeignKeyClause& clause, std::string constraintName)
{
	m_constraints.push_back( getConstraintName(constraintName) + clause.to_sql() );
	return *this;
}

ColumnDef& ColumnDef::addNotNullConstraint(eConflictResolutionType resolution, std::string constraintName)
{
	m_constraints.push_back( getConstraintName(constraintName) + "not null" + getResolution( resolution ) );
	return *this;
}

ColumnDef& ColumnDef::addPrimKeyConstraint(int autoIncrement, int descending, eConflictResolutionType resolution, std::string constraintName)
{
	std::string temp( getConstraintName(constraintName) + "primary key" );

	if( descending ) temp += " desc";
	temp += getResolution( resolution );
	if( autoIncrement ) temp += " autoincrement";

	m_constraints.push_back( temp );

	return *this;
}

ColumnDef& ColumnDef::addUniqueConstraint(eConflictResolutionType resolution, std::string constraintName)
{
	m_constraints.push_back( getConstraintName(constraintName) + "unique" + getResolution( resolution ) );
	return *this;
}

/// TODO: expand to take name and numbers
#if 0
/**
	\TODO Finish implementation
 */
class TypeName
{
public:
	TypeName() {};
	virtual ~TypeName() {};

protected:
	vector<std::string> m_names;
	int m_whole;
	int m_fraction;

	virtual std::string to_string()
	{
		return join<std::string, std::vector<std::string>::iterator>( m_names, ", " ) +
			( m_whole ? (to_string<int>(m_whole) + (m_fraction ? "," + to_string<int>(m_fraction), "" ), "" );
	};

};
#endif


ColumnDef& ColumnDef::addType( std::string rhs )
{
	m_type_names.push_back( rhs );
	return *this;
}

std::string ColumnDef::getResolution(eConflictResolutionType resolution)
{
	switch( resolution ) {
	case NONE:      return "";
	case ROLLBACK:	return " on conflict rollback";
	case ABORT:		return " on conflict abort";
	case FAIL:		return " on conflict fail";
	case IGNORE:	return " on conflict ignore";
	case REPLACE:	return " on conflict replace";
	}
	return "";
}

std::string ColumnDef::to_sql() const
{
	if( m_name.empty() || m_type_names.empty() )
        throw StatementError( "error invalid column" );

	auto fold = []( std::string init, std::string element ) { return std::move(init) + " " + element; };

	std::string type_sql = std::accumulate( m_type_names.begin(), m_type_names.end(), string(), fold );
	std::string field_sql = (m_field_size ? "(" + std::to_string(m_field_size) + ")" : "");
	std::string constraints_sql = (m_constraints.empty() ? "" : std::accumulate( m_constraints.begin(), m_constraints.end(), string(" "), fold ));

	return m_name + type_sql + field_sql + constraints_sql;
}










/** Create tables in a database

	create-table-statement   ::= CREATE [TEMP | TEMPORARY] TABLE [IF NOT EXISTS] [database-name .] table-name
									( column-def [, column-def]* [, table-constraint]* ) |
									AS select-statement
*/
CreateTableStatement::CreateTableStatement( string table_name, string database_name )
	: SQLiteStatement( )
{
	if( table_name.empty() )
        throw StatementError( "create table statement invalid without table name" );

    if( !database_name.empty() )
        m_table_name = database_name + ".";

    m_table_name += table_name;
}

CreateTableStatement::~CreateTableStatement()
{
}

ColumnDef& CreateTableStatement::addColumn(std::string name, std::string type, int field_size)
{
	m_columns.push_back( ColumnDef( name, type, field_size ) );
	return m_columns.back();
}

ColumnDef& CreateTableStatement::lastColumn()
{
	return m_columns.back();
}

CreateTableStatement& CreateTableStatement::setTempory( int tempory )
{
	m_tempory = tempory ? " temp" : "";
	return *this;
}

CreateTableStatement& CreateTableStatement::setOverwrite( int overwrite )
{
	m_overwrite = overwrite ? "" : " if not exists";
	return *this;
}

CreateTableStatement& CreateTableStatement::setSelectStatement( SelectStatement& stmt )
{
	m_select_stmt = stmt.get_sql();
	return *this;
}

CreateTableStatement& CreateTableStatement::addPrimaryKeyConstraint(eConflictClauseType resolution_type)
{
	switch( resolution_type ) {
	case ROLLBACK:	m_primary_key_conflict_clause = " on conflict rollback"; break;
	case ABORT:		m_primary_key_conflict_clause = ""; break;
	case FAIL:		m_primary_key_conflict_clause = " on conflict fail"; break;
	case IGNORE:	m_primary_key_conflict_clause = " on conflict ignore"; break;
	case REPLACE:	m_primary_key_conflict_clause = " on conflict replace"; break;
	}
	return *this;
}

CreateTableStatement& CreateTableStatement::addPrimaryKeyConstraint(std::string column_name, std::string collation_name, int is_desc)
{
	std::string temp(column_name);

	if( !collation_name.empty()) temp += " collate " + collation_name;
	if( is_desc )			     temp += " desc";

	m_primarykey_constraints.push_back( temp );
	return *this;
}

CreateTableStatement& CreateTableStatement::addUniqueConstraint(eConflictClauseType resolution_type)
{
	switch( resolution_type ) {
	case ROLLBACK:	m_unique_conflict_clause = " on conflict rollback"; break;
	case ABORT:		m_unique_conflict_clause = ""; break;
	case FAIL:		m_unique_conflict_clause = " on conflict fail"; break;
	case IGNORE:	m_unique_conflict_clause = " on conflict ignore"; break;
	case REPLACE:	m_unique_conflict_clause = " on conflict replace"; break;
	}
	return *this;
}

CreateTableStatement& CreateTableStatement::addUniqueConstraint(std::string column_name, std::string collation_name, int is_desc)
{
	std::string temp(column_name);

	if( !collation_name.empty()) temp += " collate " + collation_name;
	if( is_desc )			     temp += " desc";

	m_unique_constraints.push_back( temp );
	return *this;
}

#if 0
CreateTableStatement& CreateTableStatement::addForeignKeyConstraint(ForeignKeyClause& clause)
{
	m_foreignkey_conflict_clause = string( clause );
	return *this;
}

CreateTableStatement& CreateTableStatement::addForeignKeyConstraint(std::string column_name)
{
	m_foreignkey_constraints.push_back( column_name );
	return *this;
}
#endif // 0

CreateTableStatement& CreateTableStatement::addCheckConstraint(Expression check_constraint)
{
	if( check_constraint.is_equal( EXPR_TRUE ) )
		m_check_constraint = "";
	else
		m_check_constraint = check_constraint.to_sql();

	return *this;
}

CreateTableStatement& CreateTableStatement::addPrimaryKeyConstraintName(std::string constraint_name)
{
	if( constraint_name.empty() )
		m_primary_key_constraint_name = "";
	else
		m_primary_key_constraint_name = "constraint " + constraint_name + " ";
	return *this;
}

CreateTableStatement& CreateTableStatement::addUniqueConstraintName(std::string constraint_name)
{
	if( constraint_name.empty() )
		m_unique_constraint_name = "";
	else
		m_unique_constraint_name = "constraint " + constraint_name + " ";
	return *this;
}

CreateTableStatement& CreateTableStatement::addForeignKeyConstraintName(std::string constraint_name)
{
	if( constraint_name.empty() )
		m_foreignkey_constraint_name = "";
	else
		m_foreignkey_constraint_name = "constraint " + constraint_name + " ";

	return *this;
}

CreateTableStatement& CreateTableStatement::addCheckConstraintName(std::string constraint_name)
{
	if( constraint_name.empty() )
		m_check_constraint_name = "";
	else
		m_check_constraint_name = "constraint " + constraint_name + " ";

	return *this;
}

std::string CreateTableStatement::to_string() const
{
	if( m_columns.empty() && m_select_stmt.empty() )
        throw StatementError( "create table statement invalid without columns or a select statement" );

	auto fold = [](std::string collector, ColumnDef item ) { return std::move(collector) + ", " + item.to_sql(); };

	if( m_columns.empty() )
		ret += " as " + m_select_stmt + ';';
	else {
		ret += "( ";
		ret += std::accumulate( std::next( m_columns.begin() ), m_columns.end(), m_columns[0].to_sql(),
			[](std::string collector, ColumnDef item )
			{
				return std::move(collector) + ", " + item.to_sql();
			}
		);

		if( !m_primarykey_constraints.empty() )
			ret += ", " + m_primary_key_constraint_name + "primary key (" + fold_left<std::string>( m_primarykey_constraints, ", " ) + ")" + m_primary_key_conflict_clause;

		if( !m_unique_constraints.empty() )
			ret += ", " + m_unique_constraint_name + "unique (" + fold_left<std::string>( m_unique_constraints, ", " ) + ")" + m_unique_conflict_clause;

		if( !m_foreignkey_constraints.empty() )
			ret += ", " + m_foreignkey_constraint_name + "foreign key (" + fold_left<std::string>( m_foreignkey_constraints, ", " ) + ")" + m_foreignkey_conflict_clause;

		if( !m_check_constraint.empty() )
			ret += ", " + m_check_constraint_name + "check (" + m_check_constraint + ")";

		ret += " );";
	}

	return ret;
}

/** Create indices in a database

	indexed-column ::= column-name [ COLLATE collation-name ] [ASC | DESC]

	create-index-statement   ::= CREATE [UNIQUE] INDEX [IF NOT EXIST] [database-name .] index-name ON table-name
									( indexed-column [, indexed-column]* )
*/
CreateIndexStatement::CreateIndexStatement(std::string index_name, std::string table_name, std::string database_name) :	SQLiteStatement()
{
	if( index_name.empty() || table_name.empty() )
        throw StatementError( "create index statement invalid without table and index name" );

    m_index_name = " ";

    if( !database_name.empty() )
        m_index_name += database_name + ".";

    m_index_name += index_name;

    m_table_name = " " + table_name;
}

CreateIndexStatement& CreateIndexStatement::setUnique(bool on)
{
	m_unique = on ? " unique" : "";
	return *this;
}

CreateIndexStatement& CreateIndexStatement::setOverwrite(bool overwrite)
{
	m_overwrite = overwrite ? "" : " if not exists";
	return *this;
}

/**
	indexed-column ::= column-name [ COLLATE collation-name ] [ASC | DESC]
*/
CreateIndexStatement& CreateIndexStatement::addColumn(std::string column_name, std::string collation_name, bool is_desc)
{
	if( column_name.empty() ) {
		m_indexed_columns.push_back( "/*invalid column*/" );
		return *this;
	}

	std::string temp(column_name);

	if( !collation_name.empty())
		temp += " collate " + collation_name;

	if( is_desc )
		temp += " desc";

	m_indexed_columns.push_back( temp );

	return *this;
}

/*
	create-index-statement   ::= CREATE [UNIQUE] INDEX [IF NOT EXIST] [database-name .] index-name ON table-name
									( indexed-column [, indexed-column]* )
*/
std::string CreateIndexStatement::to_string() const
{
	if( m_index_name.empty() || m_indexed_columns.empty() )
        throw StatementError( "create index statement invalid without index name or columns" );

	return string("create") + m_unique + " index" + m_overwrite + m_index_name + " on" + m_table_name
			+ "( " + fold_left<std::string>( m_indexed_columns, ", " ) + " );";
}

/** Create views in a database

	create-view-statement    ::= CREATE [TEMP | TEMPORARY] VIEW [IF NOT EXISTS] [database-name .] view-name AS select-statement
*/
CreateViewStatement::CreateViewStatement(std::string view_name, SelectStatement& select, std::string database_name)
{
	if( !view_name.empty() ) {
		m_view_name = " ";
		if( !database_name.empty() )
			m_view_name += database_name + ".";

		m_view_name += view_name;
	}

	m_select = " " + select.get_sql();
}

CreateViewStatement& CreateViewStatement::setOverwrite(int overwrite)
{
	m_overwrite = overwrite ? "" : " if not exists";
	return *this;
}

CreateViewStatement& CreateViewStatement::setTempory(int tempory)
{
	m_tempory = tempory ? " temp" : "";
	return *this;
}

/*
	create-view-statement    ::= CREATE [TEMP | TEMPORARY] VIEW [IF NOT EXISTS] [database-name .] view-name AS select-statement
 */
std::string CreateViewStatement::to_string() const
{
	if( m_view_name.empty() || m_select.empty() )
		return "/* cannot make a create view statement */";		// should throw an exception

	return "create" + m_tempory + " view" + m_overwrite + m_view_name + " as" + m_select + ';';
}

/** Create triggers in a database

	create-trigger-statement ::= CREATE [TEMP | TEMPORARY] TRIGGER [IF NOT EXISTS] [database-name .] trigger-name [ BEFORE | AFTER | INSTEAD OF ]
					{ DELETE | INSERT | UPDATE OF column-name [, column-name]* } ON table-name [FOR EACH ROW] [WHEN expr]
					BEGIN
						insert-statement | delete-statement | select-statement | update-statement ;
						[insert-statement | delete-statement | select-statement | update-statement ;]*
					END
*/
CreateTriggerStatement::CreateTriggerStatement(std::string trigger_name, eTriggerSignals trigger_on, std::string table_name, std::string database_name)
{
	if( !trigger_name.empty() & !table_name.empty() ) {
		m_trigger_name = " ";

		if( !database_name.empty() )
			m_trigger_name += database_name + ".";

		m_trigger_name += trigger_name;

		m_table_name = " " + table_name;
	}

	switch( trigger_on ) {
	case DELETE: m_trigger_signal = " delete"; break;
	case INSERT: m_trigger_signal = " insert"; break;
	case UPDATE: m_trigger_signal = " update of *"; break;
	}
}

CreateTriggerStatement& CreateTriggerStatement::addStatement(SQLiteStatement& stmt)
{
	m_statements.push_back( stmt.get_sql() );
	return *this;
}

CreateTriggerStatement& CreateTriggerStatement::addUpdateColumn(std::string column_name)
{
	m_column_names.push_back( column_name );
	m_trigger_signal = " update of " + fold_left<std::string>( m_column_names, ", " );
	return *this;
}

CreateTriggerStatement& CreateTriggerStatement::setCondition(Expression condition)
{
	if( condition.is_equal( EXPR_TRUE ) )
		m_condition = "";
	else
		m_condition = " when " + condition.to_sql();

	return *this;
}

CreateTriggerStatement& CreateTriggerStatement::setOverwrite(int overwrite)
{
	m_overwrite = overwrite ? "" : " if not exists";
	return *this;
}

CreateTriggerStatement& CreateTriggerStatement::setTempory(int tempory)
{
	m_tempory = tempory ? " temp" : "";
	return *this;
}

CreateTriggerStatement& CreateTriggerStatement::setWhen(eWhenTypes type)
{
	switch( type ) {
	case BEFORE: 		m_when = " before"; break;
	case AFTER:			m_when = ""; break;
	case INSTEAD_OF:	m_when = " instead of"; break;
	}
	return *this;
}

std::string CreateTriggerStatement::to_string() const
{
	if( m_trigger_name.empty() )
		return "/* Cannot make a create trigger statement*/";		// should throw an exception

	auto fold = [](std::string collector, std::string item ) { return std::move(collector) + ", " + item; };

	return "create" + m_tempory + " trigger" + m_overwrite + m_trigger_name + m_when
			+ m_trigger_signal
			+ " on" + m_table_name + m_condition
			+ "\nbegin\n"
			+ "\t" + std::accumulate( std::next( m_statements.begin() ), m_statements.end(), m_statements[0], fold )
			+ ";\nend";
}


/**
 * SQLite drop statement builder class
 *
 * This (template) class uses the above defined traits
 * to create all types of drop statements
 */
template <typename DropTraits>
DropStatement<DropTraits>::DropStatement( std::string object_name, bool only_existing, std::string database_name )
		: SQLiteStatement(), m_only_existing( only_existing )
{
	if( object_name.empty() )
        throw StatementError( "No drop object name defined" );

	if( !database_name.empty() )
		m_object_name = database_name + ".";

	m_object_name += object_name;
}

template <typename DropTraits>
std::string DropStatement<DropTraits>::to_string() const
{
	return string("DROP ") + DropTraits::get_type() + (m_only_existing ? "IF EXISTS " : "") + m_object_name + ';';
}

/* explicit instantiations */
template class DropStatement<DropTable>;
template class DropStatement<DropIndex>;
template class DropStatement<DropView>;
template class DropStatement<DropTrigger>;

