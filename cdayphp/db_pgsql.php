<?php 

$test = TRUE;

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
		$this->error_message = "PostgreSQL extensions not loaded: Contact system administrator";
		return;
	    }
	}
	
	$this->is_error = FALSE;
	$this->items_position = 0;
	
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
	
	$result = pg_query($this->dbx, $sql);
	
	if (!$result)
	{
	    $this->is_error = TRUE;
	    $this->error_message = "Cannot query database: ".pg_result_error($result);
	    return(FALSE);
	}
	    
	while ($row = pg_fetch_array($result))
	{
	    $this->add_item($row['message'], $row['event_type'], $row['year'], $row['month'], $row['day']);
	    $num_found++;
	}
	
	pg_free_result($result);
	
	// reminders
	
	if ($month > 0 and $day > 0)	
	{
    	    $where = " WHERE event_type = 'R' and month <= $month and $month <= e_month and day <= $day and $day <= e_day ";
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
		$this->add_item($row['message'], $row['event_type'], FALSE, $row['month'], $row['day'], $row['e_month'], $row['e_day']);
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
    
    function record_item($type, $text, $year, $month, $day, $e_month= FALSE, $e_day =FALSE)
    {
	if (function_exists('pg_escape_string'))
	{
	    $text = pg_escape_string($text);
	}
	else
	{
	    $text = addslashes($text);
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

	$result = pg_query($this->dbx, $sql);

	if (FALSE == $result)
	{
	    $this->is_error = TRUE;
	    $this->error_message = "Cannot save data: ".pg_result_error($result).": $sql";
	    return (FALSE);
	}
	
	return(TRUE);
    
    }
    
    function wipe()
    {
	$rc = pg_query($this->dbx, "DELETE FROM events");
	
	return (FALSE != $rc);
    }
    

}

if ($test)
{
    $mydb = new DbPostgreSql('localhost', 'root', 'secret', 'cday');
    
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
