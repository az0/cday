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
// Users: ignore.

require_once('db.php');

$cfg['program_version'] = '0.52';

$mydatasource = new DataSourceRegistration(); 

if (!$mydatasource)
{
    echo ("oops: DSR failed\n");
}


//
// DATA SOURCES
// Users: configure one or more data sources.  



// Configure MySQL connection here, if applicable.
//   add_mysql(host, user, password, file, prefix)
//    host:
//	 - If database and web server are on the same machine, use localhost.
//    user:
//	 - Username to access MySQL.
//    pass:
//	 - Password to access MySQL.
//       - NULL or '' is allowed (but not secure) for no password.
//    file: name of database file
//	 - If you own your server, usually cday is fine.
//       - If you share a server, it's often your site's UNIX name.
//    prefix: prefix of table, specify to operate independent sets of data (generally not necessary).
//	 - to do: implement

$mydatasource->add_mysql('localhost','root',NULL,'cday','');


// Configure PostgreSQL connection here, if applicable.
//   add_pgsql($command_string, prefix)
//     command_string:
//       - Looks like "dbname=cday user=postgres password=notmysql port=5432 host=server".
//       - Use as many or few options as necessary.  Unspecified parameters will use system defaults.
//     prefix:
//       - Specify to operate independent sets of data (generally not necessary).
//	 - to do: implement
//      

// $mydatasource->add_pgsql("db=cday");
// $mydatasource->add_pgsql("db=cday user=postgres");
//$mydatasource->add_pgsql("dbname=cday user=postgres password=notmysql host=server");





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



//
// LANGUAGE

// Note: only English is valid at this time.

$cfg['default_language'] = 'en';





?>