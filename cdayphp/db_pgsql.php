<?php 

/* 
 * CDAY Almanac
 * Copyright (c) 2003 by Andrew Ziem.  All rights reserved.
 * http://cday.sourceforge.net
 *
 * $Id: db_pgsql.php,v 1.7 2003/09/21 05:10:34 andrewziem Exp $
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

if (preg_match('/db_pgsql.php/i', $_SERVER['PHP_SELF']))
{
    die('Do not access this page directly.');
}

$test_pgsql = FALSE;

require_once('db.php');

class DbPostgreSql extends Db
{
    var $dbx;
    

    function DbPostgreSql($db_connection)
    {	
	if (!extension_loaded('pgsql'))
	{
	    // dynamically load module (slow?) 
	    echo ("<!-- dynamically loading database extensions -->\n");
	    if (!dl('pgsql'))
	    {
		$this->is_error = TRUE;
		$this->error_message = gettext("PostgreSQL extensions not loaded");
		return;
	    }
	}
	
	$this->is_error = FALSE;
	$this->events_position = 0;
	
	//$this->dbx = @pg_connect("user=$db_user password=$db_password dbname=$db_dbname");
	//$this->dbx = pg_connect("dbname=$db_dbname");
	//$this->dbx = pg_connect("dbname=cday user=postgres");
	$this->dbx = pg_connect($db_connection);

	// how does pg_connection_status work if pg_connect returns a boolean?		
	//if (!$this->dbx or PGSQL_CONNECTION_BAD == pg_connection_status($this->dbx))
	if (!$this->dbx)
	{
	    $this->is_error = TRUE;
	    $this->error_message = "Cannot establish connection to database software";
	    // fix: add reason    
	    return;
	}
	else
	{
	
	    $result = pg_query($this->dbx, "SELECT relname FROM pg_class WHERE NOT relname~'pg_*'");
	
    	    if (!$result)
    	    {
    		$this->is_error = TRUE;
		$this->error_message = "Could not list tables in database: ".pgsql_error($this->dbx);
		return;    
	    }
	
		$found = FALSE;
	
		while ($row = pg_fetch_array($result))
		{
			//print_r($row);
			if ('events' == $row[0])
			{
				$found = TRUE;
			}
		}
	
	if (!$found)
	{
	    $this->is_error = TRUE;
	    $this->error_message = "Events table does not exist in database $db_dbname";
	    return;    
	} // end !$found
	
    } // end database connection ok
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
	
	//echo "sql = $sql\n";
	//sleep(3);
	
	//echo "sql = $sql\n";
	
	$result = pg_query($this->dbx, $sql);
	
	if (!$result)
	{
	    $this->is_error = TRUE;
	    $this->error_message = "Cannot query database: ".pg_result_error($result);
	    return(FALSE);
	}
	    
	while ($row = pg_fetch_array($result))
	{
	    $this->memorize_event($row);
	    $num_found++;
	}
	
	pg_free_result($result);
	
	// reminders
	
	if ($month > 0 and $day > 0)	
	{
    	    $where = " WHERE type = 'R' and month <= $month and $month <= e_month and day <= $day and $day <= e_day ";
	    $sql = "SELECT * FROM events $where";

    	    //echo "sql = $sql\n";

    	    $result = pg_query($this->dbx, $sql);
	
	    if (FALSE == $result)
	    {
		$this->is_error = TRUE;
		$this->error_message = "Cannot query database: ".pg_result_error($result);
		return(FALSE);
	    }
	    
	    while ($row = pg_fetch_array($result))
	    {
		$this->memorize_event($row);
		$num_found++;
	    }
	    
	    pg_free_result($result);
	    
	}
	
	// what if no data were available?
	if (0 == $num_found)
	{
	    $this->is_error = TRUE;
	    $this->error_message = "No data available";
	    return(FALSE);
	}
	
	
	return (TRUE);
    
    }
    
    function put_event($event)
    {
	extract($event);
    
	if (function_exists('pg_escape_string'))
	{
	    $message = pg_escape_string($message);
	}
	else
	{
	    $message = addslashes($message);
	}
	
	if ('B' == $type or 'S' == $type or 'H' == $type)
	{
	    // birthdays, events, holidays
	    $fields = " (type, message, year, month, day) ";
	    $values = " VALUES ('$type', '$message', $year, $month, $day) ";
	}
	elseif ('M' == $type)
	{
	    // moveable feasts (e.g. Easter)
	    $fields = " (type, message, moveable_feast) ";
	    $values = " VALUES ('$type', '$message', '$moveable_feast') ";    
	}
	elseif ('R' == $type)
	{
	    // reminders (which may span a range)
	    $fields = " (type, message, month, day, e_month, e_day) ";
	    $values = " VALUES ('$type', '$message', $month, $day, $e_month, $e_day) ";
	}	    
	else
	{
	    $this->is_error = TRUE;
	    $this->error_message = "Unknown event type $type";
	    return FALSE;
	}
	
	$sql = "INSERT INTO events $fields $values ";

	$result = pg_query($this->dbx, $sql);

	if (FALSE == $result)
	{
	    $this->is_error = TRUE;
	    $this->error_message = "Cannot save data: ".pg_result_error($result).": $sql";
	    return FALSE;
	}
	
	return TRUE;
    
    }
    
    function wipe()
    {
	$rc = pg_query($this->dbx, "DELETE FROM events");
	
	return (FALSE != $rc);
    }
    

}

if ($test_pgsql)
{
    $mydb = new DbPostgreSql($cfg['pgsql_connection']);    
    
    if (FALSE != $mydb->get_error())
    {
	echo $mydb->get_error()."\n";
    }
    else
    {
	$mydb->look();
	$events = $mydb->get_matches();
	print_r($events);
    }
}

?>
