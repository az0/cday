<?php

$wipe_mode = FALSE; // delete data before inserting
$run_from_webserver = FALSE; // do not leave set to TRUE

/*
**
** PURPOSE
**
** Run this once to import text libraries to MySQL/PostgreSQL for 
** faster operation.  From the command line, type
**
**  $ /usr/bin/php import_file.php
**
**
** CAUTION
** Don't leave this script for anyone to run this from your web server.
**
** Choose one:
**   - Leave $run_from_webserver as FALSE and use the command line.
**   - Set $run_from_web_server to TRUE once, use it, and then set it to FALSE.
**
** Deleting this file after you use it is OK.
**
** If anyone could access this from your webserver, he could mess it up
** by slowing it down or rewriting your database.
**
**
*/

/* 
 * CDAY Almanac
 * Copyright (c) 2003 by Andrew Ziem.  All rights reserved.
 * http://cday.sourceforge.net
 *
 * $Id: cday_import.php,v 1.6 2003/10/10 15:33:06 andrewziem Exp $
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 *
 */


function is_env_webserver()
/* Guess whether the script is running in a web server environment. */
{
// to do: add current user = apache
//$current_username = posix_getpwnam
  return (!empty($_SERVER['GATEWAY_INTERFACE']));
}

if (!$run_from_webserver and is_env_webserver())
{
    echo ("<P>This script does not run from web servers.</P>\n");
    die();
}

require_once('cday_cfg.php');
require_once('db_file.php');
require_once('cday_global.php');

if (is_env_webserver())
{
    set_time_limit(20 * 60); // 20 minutes maximum execution time
    echo ("</PRE>\n");
}


/* Open data source */

echo ("CDAY import: Opening data source and target...\n");

$mydbfile = new DbFile($cfg['file_path']);

if (FALSE != $mydbfile->get_error())
{
    echo ("db_file() error: ".$mydbfile->get_error()."\n");
    die();
}

/* Open target */

if ('DB_PGSQL' == $cfg['db'])
{
    require_once('db_pgsql.php');
    echo ("cday_import.php: opening PostgreSQL connection\n");    
    $mydbsql = new DbPostgreSql($cfg['pgsql_connection']);
}
else if ('DB_MYSQL' == $cfg['db'])
{
    require_once('db_mysql.php');
    echo ("CDAY Import: opening MySQL connection\n");
    $mydbsql = new DbMySql($cfg['mysql_host'], $cfg['mysql_user'], $cfg['mysql_pass'], $cfg['mysql_file']);
}    
else
{
    echo ("CDAY import: Please define a valid type of database for cfg['db'] in cday_cfg.php.\n");
}

if (FALSE != $mydbsql->get_error())
{
    echo ("db_(my/pg)sql() error: ".$mydbsql->get_error()."\n");
    die();
}

if (FALSE != $mydbfile->get_error())
{
    echo ("db_file() error: ".$mydbfile->get_error()."\n");
    die();
}


/* Search data source */

echo ("CDAY import: Getting events from source...\n");

$time_begin = time();
$mydbfile->set_memorize_mode(DB_MEMORIZE_ONE);
$mydbfile->look('*','*');
if (FALSE != $mydbfile->get_error())
{
    echo ("CDAY import: error: mydbfile->look: ".$mydbfile->get_error()."\n");
    die();
}

echo ("CDAY import: Search took ".(time() - $time_begin)." seconds.\n");

/* Wipe old data (if requested) */

if ($wipe_mode)
{
    $time_begin = time();
    $mydbsql->wipe();
    echo "Wipe took ".(time() - $time_begin)." seconds.\n";
}else
{
    echo ("CDAY import: Omitting wiping stage...\n");
    echo ("NOTE: If you want to replace existing data, enable the wipe stage.\n");
}

// Measure time of operation
$time_begin = time();

echo ("CDAY import: Writing data to target...\n");

/*
if (!$results)
{
    echo ("Error: mydbfile->get_matches: ".$mydbfile->get_error()."\n");
    die();
}
else
*/

$event_counter = 0;

while ($event = $mydbfile->get_one_event())
{
    /* Loop: read from source, write to target */
    
    $event_counter++;
    
    $rc = $mydbsql->put_event($event);

    if (!$rc)
    {
	echo ("Error adding: ".$mydbsql->get_error()."\n");
    }
}
echo ("Insert of $event_counter events took ".(time() - $time_begin)." seconds.\n");
if ($event_counter > 0)
{
    echo ("Inserted at rate ".$event_counter / (time() - $time_begin). " events/second.\n");
}

/* Done */

if (is_env_webserver())
    echo ("</PRE>\n");

?>
