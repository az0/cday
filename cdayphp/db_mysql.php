<?php

/* 
 * CDAY Almanac
 * Copyright (c) 2003 by Andrew Ziem.  All rights reserved.
 * http://cday.sourceforge.net
 *
 * $Id: db_mysql.php,v 1.14 2003/09/21 05:10:34 andrewziem Exp $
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

if (preg_match('/db_mysql.php/i', $_SERVER['PHP_SELF']))
{
    die('Do not access this page directly.');
}


$test_mysql = FALSE;

require_once('db.php');
require_once('calendar.php');


class DbMySql extends Db
{
    var $dbx;
    

    function DbMySql($db_host, $db_user, $db_password, $db_dbname)
    {	
	if (!extension_loaded('mysql'))
	{	
	    if (!dl('mysql'))
	    {
		$this->is_error = TRUE;
		$this->error_message = gettext("MySQL extensions not loaded");
		return;
	    }
	}
	
	$this->is_error = FALSE;
	$this->events_position = 0;
	
	$this->dbx = @mysql_connect($db_host, $db_user, $db_password);
	
	if (FALSE == $this->dbx)
	{
	    $this->is_error = TRUE;
	    $this->error_message = gettext("Cannot establish connection to database software");
	    return;
	}
	else
	if (!mysql_select_db($db_dbname, $this->dbx))
	{
	    // auto create table
	    echo ("<!-- auto-creating database -->\n");
	    $rc = mysql_query("CREATE DATABASE $db_dbname", $this->dbx);
	    if (FALSE == $rc)
	    {
		$this->is_error = TRUE;
		$this->error_message = gettext("Database does not exist and cannot auto-create ").mysql_error($this->dbx);
		return(FALSE);    
	    }
	    else
	    {
		if (!mysql_select_db($db_dbname, $this->dbx))
		{
	    	    $this->is_error = TRUE;
		    $this->error_message = gettext("Cannot open database file: ").mysql_error($this->dbx);
		    return (FALSE);    
		
		}
	    	    
	    }
	
	}

	$result = mysql_list_tables($db_dbname, $this->dbx);
	
	if (!$result)
	{
	    $this->is_error = TRUE;
	    $this->error_message = gettext("Cannot query tables in database: ").mysql_error($this->dbx);
	    return (FALSE);    
		
	}
	
	
	$found = FALSE;
	
	while ($row = mysql_fetch_row($result))
	{
	    if ('events' == $row[0])
	    {
		$found = TRUE;
	    }
	    
	}
	
	if (!$found)
	{
	    echo("<!-- auto-creating tables -->\n");
	    $sql = "CREATE TABLE events (".
		"eid INT PRIMARY KEY AUTO_INCREMENT, ".
		"type CHAR, ".
		"month TINYINT UNSIGNED NOT NULL, ".
		"day TINYINT UNSIGNED NOT NULL, ".
		"dow TINYINT UNSIGNED, ".
		"e_month TINYINT UNSIGNED, ". // NOT NULL for reminders
		"e_day TINYINT UNSIGNED, ". // NOT NULL for reminders
		"year SMALLINT, ". // NULL for reminders and others
		"moveable_feast CHAR(9), ". // Easter, Ash Wednesday, et. al.
		"country CHAR(3), ". // ISO 3166
		"lang CHAR(3), ". // RFC 3066 <http://www.ietf.org/rtf/rfc3066.txt>
		"message VARCHAR(255), ".
		"INDEX (day,month,year,moveable_feast), ".
		"UNIQUE (eid)) ";
    	    $rc = mysql_query($sql, $this->dbx);
	    if (FALSE == $rc)
	    {
		$this->is_error = TRUE;
		$this->error_message = gettext("Cannot auto-create table: ").mysql_error($this->dbx);
		return (FALSE);    
	    }
	}
    }
    
    function look($month = FALSE, $day = FALSE, $year = FALSE)
    {
	if ($this->is_error)
	{
	    return FALSE;
	}
	
	if (FALSE == $month)
	{
	    $month = (int) date('n');
	}
	
	if (FALSE == $day)
	{
	    $day = (int) date('d');	
	}

	if (FALSE == $year)
	{
	    $year = (int) date('Y');	
	}
	
	// birthdays, regular events, holidays
	
	$where = "WHERE (type = 'B' or type = 'S' or type='H')";
	
	if ($month> 0 and $day > 0)
	{
	    // specific days and months
	    $where .= " AND month = $month AND day = $day";	    
	}
	else
	{
	    // all days and/or months
	    if (0 == $day and 0 == $month)
	    {
		//$where = "";
	    }
	    else
	    {
		if (0 == $day)
		{
		    $where .= " AND day = $day";
		}
		else
		{
		    $where .= " AND month = $month";		
		}
		
	    }
	    
	}    
	$sql = "SELECT * FROM events $where ORDER BY YEAR";
	
	$result = mysql_query($sql, $this->dbx);
	
	if (!$result)
	{
	    $this->is_error = TRUE;
	    $this->error_message = gettext("Cannot query database: ").mysql_error($this->dbx);
	    return FALSE;
	}
	
	$num_found = 0;
	    
	while ($row = mysql_fetch_array($result))
	{
	    $this->memorize_event($row);
	    $num_found++;
	}
	

	// reminders
	
	if ($month > 0 and $day > 0)	
	{
    	    $where = " WHERE type = 'R' and month <= $month and $month <= e_month and day <= $day and $day <= e_day ";
	    $sql = "SELECT * FROM events $where";

    	    //echo "sql = $sql\n";

    	    $result = mysql_query($sql, $this->dbx);
	
	    if (!$result)
	    {
		$this->is_error = TRUE;
		$this->error_message = gettext("Cannot query database: ").mysql_error($this->dbx);
		return FALSE;
	    }
	    
	    while ($row = mysql_fetch_array($result))
	    {
		$this->memorize_event($row);
		$num_found++;
	    }
	    
	}
	
	// moveable feasts (e.g. Easter)
	
	
	$sql = "SELECT * FROM events WHERE type='M'";	    
	
	$result = mysql_query($sql, $this->dbx);
	
	if (!$result)
	{
	    $this->is_error = TRUE;
	    $this->error_message = gettext("Cannot query database: ").mysql_error($this->dbx);
	    return FALSE;
	}
	    
	while ($row = mysql_fetch_array($result))
	{
	    if ($month > 0 and $day > 0)	
	    {
		if (is_moveable_feast_today($row['moveable_feast'],$year,$month,$day))
		{
		    $this->memorize_event($row);		
		}
	    }
	    else
	    {
		$this->memorize_event($row);
	    }
	    $num_found++;
	}
	
	
	
	// anything found?
	if (0 == $num_found)
	{
	    $this->is_error = TRUE;
	    $this->error_message = gettext("No data available");
	    return FALSE;
	}
	
	return TRUE;
    }
    
    // store event in database
    function put_event($event)
    {
	extract($event);
	
	if (function_exists('mysql_real_escape_string'))
	{
	    $message = mysql_real_escape_string($message, $this->dbx);
	}
	else
	{
	    $message = mysql_escape_string($message);	
	}
	
	if ('B' == $type or 'S' == $type or 'H' == $type)
	{
	    // birthdays, events, holidays
	    $fields = " (type, message, year, month, day) ";
	    $values = " ('$type', '$message', $year, $month, $day) ";
	}
	elseif ('M' == $type)
	{
	    $fields = " (type, message, moveable_feast) ";
	    $values = " ('$type', '$message', '$moveable_feast') ";

	}
	elseif ('R' == $type)
	{
	    $fields = "(type, message ";
	    $values = "('R', '$message' ";
	    if (is_numeric($b_month) and $b_month > 0 and is_numeric($b_day) and $b_day > 0)
	    {
		// a range
		$fields .= ", month, day ";
		$values .= ", $b_month, $b_day ";
	    }
	    if (is_numeric($e_month) and $e_month > 0 and is_numeric($e_day) and $e_day > 0)
	    {
		// a range
		$fields .= ", e_month, e_day ";
		$values .= ", $e_month, $e_day ";
	    }
	    if (is_numeric($dow) and $dow > 0)
	    {
		// a range
		$fields .= ", dow ";
		$values .= ", $dow ";
	    }
	    $fields .= ")";
	    $values .= ")";
	    
	}	    
	else
	{
	    $this->is_error = TRUE;
	    $this->error_message = gettext("Unknown event type")." $type";
	    return FALSE;
	}

	$sql = "INSERT INTO events $fields VALUES $values";

	$result = mysql_query($sql, $this->dbx);

	if (!$result)
	{
	    $this->is_error = TRUE;
	    $this->error_message = gettext("Cannot save data: ").mysql_error($this->dbx).": $sql";
	    return FALSE;
	}
	
	return TRUE;
    
    }
    
    function wipe()
    {
	$rc = mysql_query("DELETE FROM events", $this->dbx);
	
	return (FALSE != $rc);
    }
    

}

if ($test_mysql)
{
    require_once('cfg.php');
    
    $mydb = new DbMySql($cfg['mysql_host'], $cfg['mysql_user'], $cfg['mysql_password'], $cfg['mysql_file']);
    
    if (FALSE != $mydb->get_error())
    {
	echo $mydb->get_error()."\n";
    }
    else
    {
	$mydb->look(5,5);
    
	$events = $mydb->get_matches();
	
	print_r($events);
    }

}

?>