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

define('DB_MEMORIZE_ALL', 1);
define('DB_MEMORIZE_ONE', 2);

require_once('db_mysql.php');

class Db
{
    var $is_error;
    var $error_message;
    var $month;
    var $day;
    var $year;
    var $events;
    var $events_position;
    var $memorize_mode; // ALL or ONE 
    
    function Db()
    {
	$this->is_error = FALSE;
	$this->events_position = 0;
    }
    
    function get_error()
    /* Returns a string explaining last error. */
    {
	if ($this->is_error)
	{
	    return ($this->error_message);
	}
	return (FALSE);
    }
    

    function memorize_event($event)
    /* Add one event to program memory. */
    {
	// "And which of you by being anxious can add one day to his span
	// 	of life?" -- Jesus, Matthew 6:27
	$this->events[] = $event;	
	return TRUE;
    }
    
    function set_memorize_mode($mode)
    /* Using DB_MEMORIZE_ONE saves memory. */
    {
	if ($mode == DB_MEMORIZE_ALL || $mode == DB_MEMORIZE_ONE)
	{
	    $this->memorize_mode = $mode;
	}
    }
    
    function get_matches()
    /* Return all found events in huge array. */
    /* Valid with DB_MEMORIZE_ALL. */
    {
	if (!is_array($this->events) or empty($this->events))
	{
	    $this->is_error = TRUE;
	    $this->error_message = gettext("No data available");
	    return FALSE;
	}
	
	return ($this->events);
    }

    function get_match($type = 'all')
    /* Return one event from memory. */
    /* Valid with DB_MEMORIZE_ALL. */    
    {
        //echo "pos=".$this->events_position." count=".count($this->events)."\n";    
	for (;$this->events_position < count($this->events); $this->events_position++)
	{
	    //echo "type = ".$this->events[$this->events_position]['type']."\n";
	    if ('M' == $this->events[$this->events_position]['type'])
	    {
		 $this->events[$this->events_position]['type'] = 'H';
	    }
	    if ($type == 'all' or $type == $this->events[$this->events_position]['type'])
	    {
		return ($this->events[$this->events_position++]);
	    }
	
	}
	return FALSE;
    }
    
    function rewind()
    {
	$this->events_position = 0;
    }
}


class DataSourceRegistration
/* Registers configuration of one or more databases of any supported type. */
{
    var $datasources;
    var $error_message;
    var $events;
    
    function DataSourceRegistration()
    {
	$this->error_message = FALSE;
	$this->events = FALSE;	
    }

    function add_mysql($host, $user, $pass, $file, $prefix)
    /* Add one MySQL configuration */
    {	
	$ds['type'] = 'mysql';
	$ds['host'] = $host;
	$ds['user'] = $user;	
	$ds['pass'] = $pass;
	$ds['file'] = $file;	
	$ds['prefix'] = $prefix;		
	$this->datasources[] = $ds;
	//array_push($this->datasources[], $ds);	
	print_r($this->datasources);
	
    }

    function add_pgsql($host, $user, $pass, $file, $prefix)
    /* Add one PostgreSQL configuration */
    {	
	$db['type'] = 'pgsql';
	$db['host'] = $host;
	$db['user'] = $user;	
	$db['pass'] = $pass;
	$db['file'] = $file;	
	$db['prefix'] = $prefix;		
	$this->datasources[] = $db;
    }

    function add_xml_rss($url)
    /* Add one RSS XML configuration */
    {	
	$db['type'] = 'xml_rss';
	$db['url'] = $url;		
	$this->datasources[] = $db;
    }

    function add_xml_rdf($url)
    /* Add one RDF XML configuration */
    {	
	$db['type'] = 'xml_rdf';
	$db['url'] = $url;		
	$this->datasources[] = $db;
    }
    
    function get_error()
    {
	if (empty($this->error_message))
	{
	    return FALSE;
	}
	
	return $this->error_message;
    }
    
    
    function open()
    {
	if (!is_array($this->datasources))
	{
	    $this->error_message = gettext('No database sources configurated');
	    return FALSE;
	}
	
    
	foreach ($this->datasources as $key => $ds)
	{
	
	    switch ($ds['type'])
	    {
		case 'mysql':
	    	    $this->datasources[$key]['mydb'] = new DbMySql($ds['host'], $ds['user'], $ds['pass'], $ds['file']);
		    break;

		case 'pgsql':
		    $this->datasources[$key]['mydb'] = new DbPgSql($ds['host'], $ds['user'], $ds['pass'], $ds['file']);
		    break;

		case 'xml_rss':
		case 'xml_rdf':		
		    // to do: implement!
		    break;	    
		    
		default:
		    // echo ("<!-- warning: cday.datasourceconfiguration: unsupported datasource -->");
		    break;
		    
	    }
	    
	    if (FALSE != $this->datasources[$key]['mydb']->get_error())
	    {
		$this->error_message = gettext('Opening data source failed: ').$this->datasources[$key]['mydb']->get_error();		
		return FALSE;
	    }	

	}
	
	return TRUE;
    
    } /* open() */
    
    function memorize()
    /* Read all events into memory.  Necessary for sorting.  */
    {
	foreach ($datasources as $ds)
	{
	    $events = $ds['mydb']->get_matches();	    
	    echo ("DEBUG ds yields:\n");
	    print_r($events);
	    $this->events = array_merge($events, $this->events);
	}	
    	
    }
    
    function sort()
    {
	/* If sort unnecessary, return quietly. */
	if (1 == count($this->datasources))
	{
	    return TRUE;
	}
	    
	/* If necessary, read event data. */	    
	if (FALSE == $this->events)
	{
	    $this->memorize();
	}
	    
	/* Sort */	    	    
	
	// to do: test sort
	function cmp_events($e1, $e2)
	{
	    if ($e1['year'] == $e2['year'])
	    {
	    	    if ($e1['month'] == $e2['month'])
		    {
	    		if ($e1['day'] == $e2['day'])
			{
			    return 0;
			}		
			else
			{
	    		     return ($e1['month'] > $e2['month']) ? -1 : 1;
			}
		    }
		    else
		    {
	    		 return ($e1['month'] > $e2['month']) ? -1 : 1;
		    }

	    }
	    else
	    {
		 // to do: check negative years
		 return ($e1['year'] > $e2['year']) ? -1 : 1;
	    }
	
	}
	
	usort($this->events, "cmp_events");
	    
	    
	return TRUE;
    
    }
    
    function look($month, $day, $year)
    /* Queries data sources.  Use before get_event(). */
    {
	foreach ($this->datasources as $ds)
	{
	    if (!$ds['mydb']->look($month, $day, $year))
	    {
		$this->error_message = $ds['mydb']->get_error();
		return FALSE;
	    }
	}
	
	return TRUE;
    }
    
    function get_event($type)
    /* Returns one event.  Use look() once before get_event(). */
    {
	/* Case of one data source */
	if (1 == count($this->datasources))
	{
	    return $this->datasources[0]['mydb']->get_match($type);
	}
	
	/* Multiple data sources requires events be read into memory and sorted */
	
	echo ("debug: this->events: ");print_r($this->events);
	
	if (FALSE == $this->events)
	{
	    echo ("debug: Multiple data sources, but no events...\n");
	    /* Events are not in memory.  Sort() implies reading them. */
	    $this->sort();
	}
	
	while ($event = next($this->events))
	{
	    if ($event['type'] == $type)
		return $event;
	}
	
	
    } /* end of get_event() */
    
    function rewind()
    {
	//assert(!is_array($this->events));
	if (1 == count($this->datasources))
	{
	    $this->datasources[0]['mydb']->rewind();
	}
	else
	{
	    print("debug: get_type this->events = ".gettype($this->events)."\n");
	    if (is_array($this->events))
	    {
		reset($this->events);
	    }
	}
    }
    
    
    function close()
    {
	foreach ($this->datasources as $ds)
	{
	    $ds['mydb']->close();
	}
	
    }


}


?>
