<?php

//
// QUICK CONFIGURATION INSTRUCTIONS
// 1. Pick a database type.
//    a. Uncomment the right type.  Comment out others.
// 2. Configure the database type
//    a. If SQL-type, configure hostname, username, password, database.
//    b. If file, configure directory.
// 3. If MySQL or PostgreSQL, run import_file.php.
//    a. From command line, run the command:
//       php import_file.php 
//



//
// INTERNAL

$cfg['program_version'] = '0.1';

define('DB_MYSQL',1);
define('DB_PGSQL',2);
define('DB_FILE',20);

define('OUT_HTML',1);
define('OUT_TEXT',2);
define('OUT_XML',2);


//
// DATABASE

$cfg['db'] = DB_MYSQL;
// $cfg['db'] = DB_MYSQL;
// $cfg['db'] = DB_FILE;


// configure text libraries here
$cfg['file_path'] = ".:./lib:../lib:../../lib";

// configure MySQL connection here
$cfg['mysql_host'] = 'localhost';
$cfg['mysql_user'] = 'root';
$cfg['mysql_password'] = NULL;
$cfg['mysql_file'] = 'cday';

// configure PostgreSQL connection here
$cfg['pgsql_connection'] = "dbname=cday user=postgres" ;
// $cfg['pgsql_connection'] = "dbname=cday user=postgres";
// $cfg['pgsql_connection'] = "dbname=cday user=postgres password=notmysql port=5432 host=server";



//
// OUTPUT

// to do: figure out interface, use text instead of HTML if applicable

$cfg['output'] = OUT_HTML; 
// $cfg['output'] = OUT_TEXT; // not yet implemented
// $cfg['output'] = OUT_XML; // switches on demand



//
// HTML options


// Generic hyperlink to an external resource for more information
$cfg['html_more_info'] = 'wikipedia.org';
$cfg['html_more_info'] = 'encyclopedia.com';
$cfg['html_more_info'] = 'none';
$cfg['html_more_info'] = 'google.com';

$cfg['html_banner'] = TRUE; // e.g., "Is Jesus the Answer?"
// $cfg['html_banner'] = FALSE;


//
// LANGUAGE

$cfg['default_language'] = 'en';





?>