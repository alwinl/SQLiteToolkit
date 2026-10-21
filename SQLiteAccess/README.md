# SQLiteAccess

SQLiteAccess is a toolkit to access SQLite databases. This toolkit comprises three main classes, a utility class and a minor class.

### Overview

The three main classes are:

- SQLiteConnection. This class encapsulates a link to the database system.
- SQLiteCompiledStatement. An instance of this class is produced by calling SQLiteConnection member function "compile" and comprises an executable chunk to do a specific task.
- SQLiteStatement is a base class. You can use this to create classes that assemble SQL code. Use the output of the SQLiteStatement::get_statement function to feed to the connection

The utility class is:

- SQLiteAccessError. This is an exception class, thrown by the system.

The minor class is:

- SQLiteStatementString. This class is both an example of how to derive from SQLiteStatement and to be used as a generic tool to create statement

### Building

### Dependencies

### Clone the Repo

### Build

### Workflow

- Create a database (connection) by instantiating an object of type SQLiteConnection.
- Either
    - Create SQLiteStatement derived objects and pass the return value of get_statement() to the SQLiteConnection objects compile function, or
    - Feed a std:string containing sql code to the compile function.
- Call the step function of the returned SQLiteCompiledStatement to execute.

There are two types of interaction you would have with a database. You eitherAction statements (insert, update and delete type statements)

### Features

### Roadmap

#### ✔ Done

#### 🔜 In Progress

#### 🚀 Future Ideas

### Contributing

Pull requests are welcome — especially for patterns, UX improvements, or new tools.

### License

**SQLiteAccess** is licensed under the GPL Licence, see [LICENSE.txt](LICENSE.txt) for more information.
