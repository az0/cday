<?php

$wipe_mode = FALSE; // delete data before inserting

/*
**
** READ ME
** DO NOT run this from your web server.
** Run this once to import text libraries to MySQL/PostgreSQL for 
** faster operation.
**
*/

if (!empty($_SERVER['GATEWAY_INTERFACE']))
{
    echo ("<P>This does not run from web servers.</P>\n");
    die();
}

require_once('cfg.php');
require_once('db_file.php');

$mydbfile = new DbFile();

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

if (FALSE != $mydbfile->get_error())
{
    echo ("db_file() error: ".$mydbfile->get_error()."\n");
    return FALSE;
}

if (FALSE != $mydbsql->get_error())
{
    echo ("db_xxsql() error: ".$mydbsql->get_error()."\n");
    return FALSE;
}

$time_begin = time();
$mydbfile->look(0,0);
echo "Search took ".(time() - $time_begin)." seconds.\n";



if ($wipe_mode)
{
    $time_begin = time();
    $mydbsql->wipe();
    echo "Wipe took ".(time() - $time_begin)." seconds.\n";
    
}    

$time_begin = time();
$results = $mydbfile->get_matches();

foreach ($results as $result)
{
    if ('B' == $result['type'] or 'S' == $result['type'])
    {
	$rc = $mydbsql->record_item($result['type'],$result['text'],$result['year'],$result['month'],$result['day']);
    }
    elseif ('R' == $result['type'])
    {
	//print_r($result);sleep(1000);
	$rc = $mydbsql->record_item($result['type'],$result['text'],FALSE,$result['b_month'],$result['b_day'],$result['e_month'],$result['e_day']);    
    }
    if (FALSE == $rc)
    {
	echo ("Error adding: ".$mydbsql->get_error()."\n");
    }
}
echo "Insert took ".(time() - $time_begin)." seconds.\n";


?>
