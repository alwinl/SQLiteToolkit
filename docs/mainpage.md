# The origin of the SQLiteToolkit {#origin_story}

I started this project many years ago after reading **_Building Scalable Database Applications_** by _Peter M. Heinkiens_.

It was the height of object-oriented design, and the problem statement resonated with me: _How do you map C++ classes onto a database?_

The author's solution was to recognise what he called an _impedance mismatch_ between the way classes are represented and implemented, and the way databases are queried and manipulated. The book develops an architecture for object persistence intended to address this mismatch.

As a side quest, the author also argues that a similar mismatch exists between a GUI and C++ classes. Intrigued by these ideas, I decided to implement the concepts presented in the book and started this project.

As mentioned, the book focuses primarily on the layer between a database and an application. However, to turn the ideas into something concrete, I needed to choose a database technology. I settled on SQLite for several reasons:

- **Embedded:** SQLite doesn't use a client/server model. Its library can be compiled directly into an application, making it simple to incorporate.
- **Open source:** I didn't want to risk building something that could become obsolete because of a company's business decisions.
- **A simple, well-documented API:** SQLite provides a C API that can be as simple or as sophisticated as the application requires.
- **Widely used:** SQLite is arguably one of the most widely deployed database systems in the world.
- **Local storage:** It uses the local filesystem, avoiding the need for a separate database server.

I quickly realised that the architecture described in the book required a fair amount of supporting code. This is where the toolkit analogy began to take shape. Rather than building everything as part of a single implementation, I would develop a collection of layers and components that could be used by the eventual implementation of the ideas in the book.

After a while, though, I struggled to find a practical application for the library in the projects I was working on, and I started to lose interest.

SQLite, however, is a fantastic project. So, even though I wasn't actively using it, I kept reading about it and exploring its documentation.

Then one day I came across [SQLite As An Application File Format](https://sqlite.org/appfileformat.html), and something clicked.

I had started developing graphical applications, and resource management had become something of a pain. Storing and retrieving shader sources, textures, mesh data, materials, and all the other assets that go into a graphical application was becoming increasingly cumbersome.

I realised this was a very specific itch I could scratch. Instead of treating all these resources as individual files, why not store them in a database?

And that's where the project found its purpose.

## API Reference

See the [Transaction Statements](@ref transaction_statements)
documentation for the available transaction and savepoint classes.
