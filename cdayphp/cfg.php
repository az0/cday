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
$cfg['file_path'] = "/home/cday/devel/lib";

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


// WILL BE IMPLEMENTED SOON
define('HTML_MORE_INFO_WIKIPEDIA',1);
define('HTML_MORE_INFO_GOOGLE',2);
$cfg['html_more_info'] = HTML_MORE_INFO_WIKIPEDIA;


?>
