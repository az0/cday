<?php

/*
 * CDAY Almanac
 * Copyright (C) 2003 by Andrew Ziem.  All rights reserved.
 * Licensed under the GNU General Public License.  See COPYING for details.
 *
 * $Id: cday_cfg.php,v 1.7 2003/09/21 05:10:34 andrewziem Exp $
 *
 * Configuration.
 *
 */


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



//
// DATA SOURCE

// Pick one of these.
$cfg['db'] = 'DB_MYSQL';
// $cfg['db'] = 'DB_PGSQL';
// $cfg['db'] = 'DB_FILE'; // not recommended


// If using DB_FILE data source, configure text libraries here.
// You will need to use these once to import text libraries.
// Separate multiple directories using a colon.
$cfg['file_path'] = ".:./lib:../lib:../../lib";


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

$cfg['mysql_host'] = 'localhost';
$cfg['mysql_user'] = 'root';
$cfg['mysql_pass'] = '';
$cfg['mysql_file'] = 'cday';


// Configure PostgreSQL connection here, if applicable.
//      

//$mydatasource->add_pgsql("dbname=cday user=postgres password=notmysql host=server");
$cfg['pgsql_connection'] = "dbname=cday user=postgres" ;
// $cfg['pgsql_connection'] = "dbname=cday user=postgres";
// $cfg['pgsql_connection'] = "dbname=cday user=postgres password=notmysql port=5432 host=server";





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