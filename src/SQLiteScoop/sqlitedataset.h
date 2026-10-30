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

#ifndef SQLITEDATASET_H
#define SQLITEDATASET_H

#include <vector>
#include <string>

class SQLiteConnection;
class SQLiteResolver;

class SQLiteDataSet
{
public:
    virtual ~SQLiteDataSet() {};

    // Schema CRUD
    bool create_table( bool overwrite = true, bool tempory = false );

    // CRUD operations
    bool create_record();
	int retrieve_records();
    int update_record();
    int delete_record();

protected:
	/** Protected constructor. Only derived classes are allowed to be instances */
    SQLiteDataSet( SQLiteConnection& a_conn, std::string a_table_name );

    void add_resolver( SQLiteResolver* resolver );

    virtual void process_record() = 0;

private:
	SQLiteConnection& connection;
	std::string table_name;

	std::vector<SQLiteResolver *> resolvers;
};

#endif // SQLITEDATASET_H
