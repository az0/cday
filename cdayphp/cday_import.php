<?php

$wipe_mode = TRUE; // delete data before inserting
$run_from_webserver = FALSE; // do not leave set to TRUE

/*
**
** READ ME
**
** DO NOT run this from your web server.
**
** This file should NOT be accessible by your web server.  Reown it (e.g.,
** using chown) or remove it.
**
** Run this once to import text libraries to MySQL/PostgreSQL for 
** faster operation.  From the command line, type [php import_file.php].
**
**	
**
*/

//$current_username = posix_getpwnam

if (!$run_from_webserver and (!empty($_SERVER['GATEWAY_INTERFACE'])))
// to do: add current user = apache
{
    echo ("<P>This script does not run from web servers.</P>\n");
    die();
}

require_once('cfg.php');
require_once('db_file.php');

/* open source */
$mydbfile = new DbFile($cfg['file_path']);

if (FALSE != $mydbfile->get_error())
{
    echo ("db_file() error: ".$mydbfile->get_error()."\n");
    return FALSE;
}

/* target */

if (DB_PGSQL == $cfg['db'])
{
    require_once('db_pgsql.php');
    $mydbsql = new DbPostgreSql($cfg['pgsql_connection']);
}
if (DB_MYSQL == $cfg['db'])
{
    require_once('db_mysql.php');
    $mydbsql = new DbMySql($cfg['mysql_host'], $cfg['mysql_user'], $cfg['mysql_password'], $cfg['mysql_file']);
}    

if (FALSE != $mydbsql->get_error())
{
    echo ("db_(my/pg)sql() error: ".$mydbsql->get_error()."\n");
    return FALSE;
}

if (FALSE != $mydbfile->get_error())
{
    echo ("db_filel() error: ".$mydbfile->get_error()."\n");
    return FALSE;
}


/* operation begins here with search */

$time_begin = time();
$mydbfile->look('*','*');
if (FALSE != $mydbfile->get_error())
{
    echo ("Error: mydbfile->look: ".$mydbfile->get_error()."\n");
    die();
}


echo ("Search took ".(time() - $time_begin)." seconds.\n");

/* wipe old data, if requested */

if ($wipe_mode)
{
    $time_begin = time();
    $mydbsql->wipe();
    echo "Wipe took ".(time() - $time_begin)." seconds.\n";
}else
{
    echo ("Omitting wiping stage...\n");
    echo ("NOTE: If you want to replace existing data, enable the wipe stage.\n");
}

$time_begin = time();

/* get local copy of data */

$results = $mydbfile->get_matches();

if (!$results)
{
    echo ("Error: mydbfile->get_matches: ".$mydbfile->get_error()."\n");
    die();
}
else
{
    /* loop write to target */
    foreach ($results as $result)
    {
        $rc = $mydbsql->put_event($result);

	if (!$rc)
	{
	    echo ("Error adding: ".$mydbsql->get_error()."\n");
	}	
    }
}
echo "Insert took ".(time() - $time_begin)." seconds.\n";

/* done */

?>
