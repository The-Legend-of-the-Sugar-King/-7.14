# MySQL Connector/C++ project setup

This project is configured for the installed 64-bit packages without changing either installation:

- Qt: `D:\QT\6.11.0\msvc2022_64`
- Connector/C++: `C:\MySQL_C++_connector\mysql-connector-c++-9.6.0-winx64`
- MySQL Server: `C:\Program Files\MySQL\MySQL Server 8.0`

`MySqlConnectorRoot` in `超市收银系统/超市收银系统.vcxproj`
is the one build-time path. Update it only if Connector/C++ moves. The MySQL
Server directory is deliberately not a link path: Connector/C++ communicates
with the running server over TCP, and this project does not use the C client API.

The project links the Connector/C++ import library `mysqlcppconn.lib`. After
every Debug or Release build, it copies the matching runtime files beside the
executable:

- `mysqlcppconn-10-vs14.dll`
- `libssl-3-x64.dll`
- `libcrypto-3-x64.dll`

The post-build step also runs `windeployqt --release --no-translations` from
the configured Qt installation so the Qt runtime DLLs and the `platforms`
plugin are placed beside the executable.

The application connects to MySQL through Connector/C++'s JDBC API, so it does
not link `libmysql.lib` or `mysqlcppconn-static.lib`. Mixing these libraries
with the Connector DLL is unnecessary and can introduce incompatible runtime
dependencies.

Connector/C++ supplies a release-runtime DLL only. For that reason the project
uses `/MD` and Qt's release runtime for `Debug|x64` as well, while preserving
debug symbols and the Debug output directory. Do not change that configuration
back to `/MDd` unless you also install a matching debug Connector/C++ DLL; doing
so causes a debug/release C++ runtime conflict when the connection is destroyed.

To validate the configured executable without opening the main window, build
the `x64` configuration and run it with `--connection-test`. Exit code `0`
means that Connector/C++, the account, and the configured schema all worked.
