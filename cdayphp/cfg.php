<?php

$program_version = '0.1';

define('DB_MYSQL',1);
define('DB_PGSQL',2);
define('DB_FILE',20);

define('OUT_HTML',1);
define('OUT_TEXT',2);
define('OUT_XML',2);


//
// LANGUAGE

$cfg['default_language'] = 'en';


//
// DATABASE

$cfg['db'] = DB_MYSQL;
// $cfg['db'] = DB_MYSQL;
// $cfg['db'] = DB_FILE;

// configure text libraries
//$cfg['file_path'] = ".:./lib";
$cfg['file_path'] = "/home/cday/lib";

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
// $cfg['output'] = OUT_XML;// not yet implemented


//
// HTML options


// Generic hyperlink to an external resource for more information
$cfg['html_more_info'] = 'wikipedia.org';
$cfg['html_more_info'] = 'encyclopedia.com';
$cfg['html_more_info'] = 'none';
$cfg['html_more_info'] = 'google.com';


?>
