<?php

/* 
 * CDAY Almanac
 * Copyright (c) 2003 by Andrew Ziem.  All rights reserved.
 * http://cday.sourceforge.net
 *
 * $Id: db_file.php,v 1.11 2005/06/21 01:28:09 andrewziem Exp $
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

// "All things were made by God, and without him was not any 
// 	thing made that was made."


if (preg_match('/db_file.php/i', $_SERVER['PHP_SELF']))
{
    die('Do not access this page directly.');
}


$test_dbfile = FALSE;

require_once('db.php');
require_once('calendar.php');


class DbFile extends Db
{
    var $search_files; // files to be searched
    var $search_paths;
    var $months;
    var $fp;

    function DbFile($in_paths)
    // constructor
    {
	$paths = explode(":",$in_paths);
	foreach ($paths as $path)
	{
	    if (is_dir($path))
	    {
		$this->search_paths[] = $path;
	    }
	}
	
	if (!is_array($this->search_paths) or 0 == array_count_values($this->search_paths))
	{
    	    $this->search_paths[] = getcwd();	
	}
	
	/* do not internationalize these months */	
	$this->months = array('Jan','Feb','Mar','Apr','May','Jun','Jul','Aug','Sep','Oct','Nov','Dec');

    }

    function matches($month,$day)
    // does MM/DD match current criteria?
    {

	if ($this->month > 0 and ($month != $this->month))
	    return(FALSE);
	
	if ($this->day > 0 and ($day != $this->day))
	    return(FALSE);
	

	return TRUE;
    
    }
    

    function matches_range($b_month,$b_day,$e_month,$e_day)
    {
	if ($this->month > 0 and !($b_month <= $this->month) and ($this->month <= $e_month))
	    return(FALSE);
	
	if ($this->day > 0 and !($b_day <= $this->day) and ($this->day<= $e_day))	
	    return(FALSE);
	
	return TRUE;
    }
    
    function look($month = FALSE, $day = FALSE, $year = FALSE)
    // Look for matches and save them internally.
    // Returns boolean indicating success.
    {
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
		
        $this->month = $month;
	$this->day = $day;
	$this->year = $year;	
	
	$file_list = array();

	foreach ($this->search_paths as $search_path)
	{
	    $rc = $this->find_files($search_path);
	    
	    if (FALSE != $rc)
	    {
		$file_list = array_merge($file_list, $rc);
	    }
	}
	
	if (FALSE == $file_list || empty($file_list))
	{
	    $this->is_error = TRUE;
	    $this->error_message = gettext("No data files found");
	    return FALSE;
	}	
	
	if ($this->DB_MEMORIZE_ALL)
	{
	    foreach ($file_list as $fname)
	    {
		$this->search_file($fname);
	    }
	}
	else
	{
	    $this->search_files = $file_list;
	    $this->fp = FALSE;
	}
	
	return TRUE;
    }
    
    function search_file($one, $fname = NULL)
    // Searches a file for matches.  
    // If $one, then return first match.
    // If not $one, then memorize all matches.
    // The file format is derived from Patrick Kincaid's TODAY/PC.    
    {

	// The LORD searches all hearts and understands
	//	all the imaginations of the thoughts
	
	// to do: open file?
	
	if (!is_resource($this->fp))
	{
	    return FALSE;
	}

	while (is_resource ($this->fp) and !feof($this->fp))
	{
	    $line = trim(fgets($this->fp, 4096));    
	    $type = substr($line, 0, 1);
	    $natural_position = ftell($this->fp);
	    if ('B' == $type || 'S' == $type)
	    {
		// birthdays, events
    		if (eregi("^([BS])([0-9]{2})([0-9]{2})([0-9 ]{4}) ", $line, $regs))
		{
		    unset($event);
		    $event['type'] = $regs[1];
		    $event['month'] = (int) $regs[2];
		    $event['day'] = (int) $regs[3];
		    $event['year'] = (int) $regs[4];
		    if ('    ' == $regs[4])
		    {
			$event['year'] = 'NULL';
		    }
		    $event['message'] = substr($line, 10);
		    // sneak look at next line
		    $next_found = FALSE;
		    while (eregi("^".substr($line,0,9)."C", ($next_line = fgets($this->fp, 4096)), $next_regs))
		    {
			$next_found = TRUE;
			$event['message'] .= " ".substr($next_line, 10);
		    }
		    if (!$next_found)
		    {
			fseek($this->fp,$natural_position);
		    }
		    
		    if ($this->matches($event['month'],$event['day']))
		    {	    
			if ($one)		    
			{
			    return $event;
			}
			else
			{
			    $this->memorize_event($event);
			}

		    }
		}
	    }
	    elseif ('R' == $type)
	    {
		// reminders (range specified)
    		if (eregi("^([R])([0-9]{2})([0-9]{2})([0-9 ]{2})([0-9 ]{2})([0-9 ]{1})", $line, $regs))
		{		    
		    unset($event);	
		    $event['type'] = 'R';		    	
		    $event['b_month'] = (int) $regs[2];
		    $event['b_day'] = (int) $regs[3];
		    $event['e_month'] = (int) $regs[4];
		    $event['e_day'] = (int) $regs[5];
		    $event['dow'] = (int) $regs[6];
		    $event['message'] = substr($line, 10);
		    print_r($event);
		    if ($this->matches_range($event['b_month'],$event['b_day'],$event['e_month'],$event['e_day']))
		    {	    
			if ($one)		    
			{
			    return $event;
			}
			else
			{
			    $this->memorize_event($event);
			}			
		    }
		}
	    
	    }
	    elseif ('M' == $type)
	    {
		if (eregi("^([M])([[:alnum:]]+) ", $line, $regs))
		{    	    
		// moveable feasts (e.g. Easter)
		    $event['type'] = 'M';		    			
		    $event['message'] = substr($line, 10);
		    $event['moveable_feast'] = $regs[2];
		    
		    if ($this->day > 0 and $this->month > 0)
		    {
			if (is_moveable_feast_today($event['moveable_feast'], $this->year, $this->month, $this->day))
			{
			    if ($one)		    
			    {
				return $event;
			    }
			    else
			    {
				$this->memorize_event($event);
			    }			
			    
			}
		    }	
		    else
		    {
			if ($one)		    
			{
			    return $event;
			}
			else
			{
			    $this->memorize_event($event);
			}			
			
		    }	    
		}
	    }
	    
	    
	}
    

    }
    
    
    
    function get_one_event()
    // Gets one event directly from the file.
    // Different from other method because it does not read entire file
    // into memory.
    {
	$event = FALSE;
	
	while ($event == FALSE)
	{
	    if ($this->fp and feof($this->fp))
	    {
		fclose($this->fp);
		$this->fp = FALSE;
	    }
	    if (!$this->fp)
	    {	
		if (!is_array($this->search_files))
		{
		    return FALSE;
		}
		$fname = array_pop($this->search_files);
		if (NULL == $fname)
		{
		    return FALSE;
		}
		else
		{
		    echo ("debug: opening $fname\n");
		    $this->fp = fopen($fname,'r');
		}
	    }
	    $event = $this->search_file(TRUE);
	    if ($event)
	    return $event;
	}	    
	
	return FALSE;

    }
    
    
    function get_month_extension($month)
    {	
	return ($this->months[$month - 1]);
    }
    
    function month_extension_matches($fname)
    {
	if (0 == $this->month)
	{
	    // all months
	    foreach($this->months as $m)
	    {
		//echo "$m vs $fname";		
		if (eregi($m.'$',$fname))
		{
		    return TRUE;		
		}
	    
	    }
	    return FALSE;
	    
	}
	// specific month
	return(eregi('.'.$this->get_month_extension($this->month).'$',$fname));

    }
    
    function find_files($path)
    // Find files in the path with the following extensions: 
    //  - .own
    //  - .all
    //  - .[month, first 3 characters]
    {
    	if ($dir = opendir($path))
	{
	    while (($fname = readdir($dir)) != FALSE)
	    {
		if (eregi(".own$",$fname) || eregi(".all$",$fname) || $this->month_extension_matches($fname))
		{
		    $found_files[] = $path.'/'.$fname;	
		    //echo ("matches: $path/$fname\n");
		}
	    }
	}

	if (isset($found_files))
	{
	    return($found_files);
	}

	// no matches	
	return(FALSE);
	
    }
    
};


if ($test_dbfile)
{
    require_once('cfg.php');
    
    echo ("Initilizing DbFile for test...\n");
    $MyDbFile = new DbFile($cfg['file_path']);

    echo ("Looking...\n");    
    $MyDbFile->look(4,11);
    
    echo ("Getting matches...\n");    
    $items = $MyDbFile->get_matches();

    echo ("Matches...\n");        
    print_r($items);
}

?>