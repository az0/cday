<?php

/*
// READ ME
// DO NOT run this from your web server.
// Run this once to import text libraries to MySQL for faster operation.
*/

if (!empty($_SERVER['GATEWAY_INTERFACE']))
{
    echo ("<P>This does not run from web servers.</P>\n");
    print_r($_SERVER);
    die();
}

require_once('db_file.php');
require_once('db_mysql.php');
require_once('db_pgsql.php');
require_once('cfg.php');

$mydbfile = new DbFile();
//$mydbmysql = new DbMySql('localhost','root','secret','cday');
$mydbmysql = new DbPostgreSql('localhost','root','secret','cday');


if (FALSE != $mydbfile->get_error())
{
    echo ("db_file() error: ".$mydbfile->get_error()."\n");
    return FALSE;
}


if (FALSE != $mydbmysql->get_error())
{
    echo ("db_mysql() error: ".$mydbmysql->get_error()."\n");
    return FALSE;
}

$time_begin = time();
$mydbfile->look(0,0);
echo "Search took ".(time() - $time_begin)." seconds.\n";

$mydbmysql->wipe();

$results = $mydbfile->get_matches();

foreach ($results as $result)
{
    if ('B' == $result['type'] or 'S' == $result['type'])
    {
	$rc = $mydbmysql->record_item($result['type'],$result['text'],$result['year'],$result['month'],$result['day']);
    }
    elseif ('R' == $result['type'])
    {
	//print_r($result);sleep(1000);
	$rc = $mydbmysql->record_item($result['type'],$result['text'],FALSE,$result['b_month'],$result['b_day'],$result['e_month'],$result['e_day']);    
    }
    if (FALSE == $rc)
    {
	echo ("Error adding: ".$mydbmysql->get_error()."\n");
    }
}
echo "Importing took ".(time() - $time_begin)." seconds.\n";


?>
