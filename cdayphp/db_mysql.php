<?php

/* 
 * CDAY Almanac
 * Copyright (c) 2003 by Andrew Ziem.  All rights reserved.
 * http://cday.sourceforge.net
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

$test_mysql = FALSE;

require_once('db.php');

class DbMySql extends Db
{
    var $dbx;
    

    function DbMySql($db_host, $db_user, $db_password, $db_dbname)
    {	
	if (!extension_loaded('mysql'))
	{
	    $this->is_error = TRUE;
	    $this->error_message = "MySQL extensions not loaded: Contact system administrator";
	    return;
	}
	
	$this->is_error = FALSE;
	$this->items_position = 0;
	
	$this->dbx = @mysql_connect($db_host, $db_user, $db_password);
	
	if (FALSE == $this->dbx)
	{
	    $this->is_error = TRUE;
	    $this->error_message = "Cannot establish connection to database software";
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
		$this->error_message = "Database does not exist and cannot auto-create ".mysql_error($this->dbx);
		return(FALSE);    
	    }
	    else
	    {
		if (!mysql_select_db($db_dbname, $this->dbx))
		{
	    	    $this->is_error = TRUE;
		    $this->error_message = "Cannot open database file: ".mysql_error($this->dbx);
		    return (FALSE);    
		
		}
	    	    
	    }
	
	}

	$result = mysql_list_tables($db_dbname, $this->dbx);
	
	if (!$result)
	{
	    $this->is_error = TRUE;
	    $this->error_message = "Cannot query tables in database: ".mysql_error($this->dbx);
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
		"event_type CHAR, ".
		"month TINYINT UNSIGNED NOT NULL, ".
		"day TINYINT UNSIGNED NOT NULL, ".
		"dow TINYINT UNSIGNED, ".
		"e_month TINYINT UNSIGNED, ". // NOT NULL for reminders
		"e_day TINYINT UNSIGNED, ". // NOT NULL for reminders
		"year SMALLINT, ". // NULL for reminders
		"country CHAR(3), ". // ISO 3166
		"lang CHAR(3), ". // RFC 3066 <http://www.ietf.org/rtf/rfc3066.txt>
		"message VARCHAR(255), ".
		"UNIQUE (eid)) ";
    	    $rc = mysql_query($sql, $this->dbx);
	    if (FALSE == $rc)
	    {
		$this->is_error = TRUE;
		$this->error_message = "Cannot auto-create table: ".mysql_error($this->dbx);
		//echo "sql = $sql\n";
		return (FALSE);    
	    }
	}
    }
    
    function look($month = FALSE, $day = FALSE)
    {
	if ($this->is_error)
	{
	    return(FALSE);
	}
	
	if (FALSE == $month or FALSE == $day)
	{
	    $month = (int) date('n');
	    $day = (int) date('d');
	}
	
	// birthdays, regular events
	
	$where = "WHERE (event_type = 'B' or event_type = 'S')";
	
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
	
	//echo "sql = $sql\n";
	//sleep(3);
	
	
	//echo "sql = $sql\n";
	
	$result = mysql_query($sql, $this->dbx);
	
	if (FALSE == $result)
	{
	    $this->is_error = TRUE;
	    $this->error_message = "Cannot query database: ".mysql_error($this->dbx);
	    return(FALSE);
	}
	    
	while ($row = mysql_fetch_array($result))
	{
	    $this->add_item($row['message'], $row['event_type'], $row['year'], $row['month'], $row['day']);
	    $num_found++;
	}
	
	// reminders
	
	if ($month > 0 and $day > 0)	
	{
    	    $where = " WHERE event_type = 'R' and month <= $month and $month <= e_month and day <= $day and $day <= e_day ";
	    $sql = "SELECT * FROM events $where";

    	    //echo "sql = $sql\n";

    	    $result = mysql_query($sql, $this->dbx);
	
	    if (FALSE == $result)
	    {
		$this->is_error = TRUE;
		$this->error_message = "Cannot query database: ".mysql_error($this->dbx);
		return(FALSE);
	    }
	    
	    while ($row = mysql_fetch_array($result))
	    {
		$this->add_item($row['message'], $row['event_type'], FALSE, $row['month'], $row['day'], $row['e_month'], $row['e_day']);
		$num_found++;
	    }
	    
	}
	
	// post reminders
	if ($num_found == mysql_num_rows($result))
	{
	    $this->is_error = TRUE;
	    $this->error_message = "No data available";
	    return(FALSE);
	}
	
	
	return (TRUE);
    
    }
    
    function record_item($type, $text, $year, $month, $day, $e_month= FALSE, $e_day =FALSE)
    {
	if (function_exists('mysql_real_escape_string'))
	{
	    $text = mysql_real_escape_string($text, $this->dbx);
	}
	else
	{
	    $text = mysql_escape_string($text);	
	}
	
	if ('B' == $type or 'S' == $type)
	{
	    $fields = " (event_type, message, year, month, day) ";
	    $values = " VALUES ('$type', '$text', $year, $month, $day) ";
	}
	elseif ('R' == $type)
	{
	    $fields = " (event_type, message, month, day, e_month, e_day) ";
	    $values = " VALUES ('$type', '$text', $month, $day, $e_month, $e_day) ";
	}	    
	$sql = "INSERT INTO events $fields $values ";

	$result = mysql_query($sql, $this->dbx);

	if (FALSE == $result)
	{
	    $this->is_error = TRUE;
	    $this->error_message = "Cannot save data: ".mysql_error($this->dbx).": $sql";
	    return (FALSE);
	}
	
	return (TRUE);
    
    }
    
    function wipe()
    {
	$rc = mysql_query("DELETE FROM events", $this->dbx);
	
	return (FALSE != $rc);
    }
    

}

if ($test_mysql)
{
    $mydb = new DbMySql($cfg['mysql_host'], $cfg['mysql_user'], $cfg['mysql_password'], $cfg['mysql_file']);
    
    if (FALSE != $mydb->get_error())
    {
	echo $mydb->get_error()."\n";
    }
    else
    {
	$mydb->look();
    
	$items = $mydb->get_matches();
	
	print_r($items);
    }

}

?>
