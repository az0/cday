<?php


//
// QUICK CONFIGURATION INSTRUCTIONS
// 1. Pick a database type.
//    a. Uncomment the right type.  Comment out others.
// 2. Configure the database type
//    a. If SQL-type, configure hostname, username, password, database.
//    b. If file, configure directory.
// 3. If using PostgreSQL, initilize database structures using
//    create.postgres.sql file.
// 4. If MySQL or PostgreSQL, run import_file.php.
//    a. From command line, run the command:
//       php import_file.php



//
// INTERNAL

$cfg['program_version'] = '0.51';

define('DB_MYSQL',1);
define('DB_PGSQL',2);
define('DB_FILE',3);

define('OUT_HTML',1);
define('OUT_TEXT',2);
define('OUT_XML',3);


//
// DATABASE

// Pick one of these.
$cfg['db'] = DB_MYSQL;
// $cfg['db'] = DB_PGSQL;
// $cfg['db'] = DB_FILE;

// If using DB_FILE, configure text libraries here.
// You will need to use these once to import text libraries.
// Separate multiple directories using a colon.
$cfg['file_path'] = ".:./lib:../lib:../../lib";

// Configure MySQL connection here, if applicable.
$cfg['mysql_host'] = 'localhost';
$cfg['mysql_user'] = 'root';
$cfg['mysql_password'] = NULL;
$cfg['mysql_file'] = 'cday';

// Configure PostgreSQL connection here, if applicable.
$cfg['pgsql_connection'] = "dbname=cday user=postgres" ;
// $cfg['pgsql_connection'] = "dbname=cday user=postgres";
// $cfg['pgsql_connection'] = "dbname=cday user=postgres password=notmysql port=5432 host=server";



//
// OUTPUT

// Leave this as is.
$cfg['output'] = OUT_HTML;
// $cfg['output'] = OUT_TEXT; // not yet implemented
// $cfg['output'] = OUT_XML; // switches on demand



//
// HTML OPTIONS
//


// EXTERNAL REFERENCE / SMART LINKS
// Pick only one of the following options by uncommenting it and commenting the
// the others.  No other options are valid.
$cfg['html_more_info'] = 'wikipedia.org';
// $cfg['html_more_info'] = 'encyclopedia.com';
// $cfg['html_more_info'] = 'none';
//$cfg['html_more_info'] = 'google.com';


// A BANNER
$cfg['html_banner'] = TRUE; // e.g., "Is Jesus the Answer?"
// $cfg['html_banner'] = FALSE;


//
// LANGUAGE

// Note: only English is valid at this time.

$cfg['default_language'] = 'en';





?>