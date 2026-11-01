# Layer 2, SQLiteBuilder

## Overview

This is the second layer in the toolkit. It is possible to completely ignore this layer and write your own SQL statements and feed them to the SQLiteAccess layer.

However you can use SQLiteBuilder to programatically construct SQL statements.

Most classes in this layer are derived from SQLiteStatement. These classes all override the pure virtual function **to_sql()**, which is called by **SQLiteStatement::get_sql()**

The return value of this function can be fed to the **SQLiteConnection::compile()** function.

## Workflow

- Instantiate one of the derived classes
- Call member functions to configure the object
- Retrieve the SQL string using the get_sql() function
- Feed this to a SQLiteConnection as described in the first layer

## Tour of the main classes

SQLiteBuilder provides classes for both data definition (DDF) and data manipulation (DMF).

Data manipulation is provided by the following classes

- InsertStatement (Create)
- SelectStatement (Retrieve)
- UpdateStatement (Update)
- DeleteStatement (Delete)

Data definition is provided by the following classes

- CreateTableStatement
- CreateIndexStatement
- CreateViewStatement
- CreateTriggerStatement
- DropTableStatement
- DropIndexStatement
- DropViewStatement
- DropTriggerStatement

Transaction management is provided by the following classes

- BeginTransactionStatement
- DeferredTransactionStatement
- ImmediateTransactionStatement
- ExclusiveTransactionStatement
- CommitTransactionStatement
- SavepointTransactionStatement
- ReleasepointTransactionStatement
- RollbackTransactionStatement
