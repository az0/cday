<?php

/* 
 * CDAY Almanac
 * Copyright (c) 2003 by Andrew Ziem.  All rights reserved.
 * http://cday.sourceforge.net
 *
 * $Id: db.php,v 1.12 2003/09/21 05:10:34 andrewziem Exp $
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

if (preg_match('/db.php/i', $_SERVER['PHP_SELF']))
{
    die('Do not access this page directly.');
}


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

    function get_event($type = 'all')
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



?>
