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
 */

#ifndef SQLITEOBJECTSET_H
#define SQLITEOBJECTSET_H

#if 0

/** \brief
 * This class implements persistence for complete objects.
 * it can use multiple datasets if an object is stored in multiple tables
 */
class SQLiteObjectSet
{
public:
	SQLiteObjectSet();
	virtual ~SQLiteObjectSet();

	/* record selection */
	int add_filter();

	/* record navigation */
	int seek();
	int next();

	/* record manipulation */
	int append();
	int write();

	int select();
	int read();

protected:

private:
};
#endif // 0

#endif // SQLITEOBJECTSET_H
