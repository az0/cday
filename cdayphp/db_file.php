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

// "All things were made by God, and without him was not any 
// 	thing made that was made."


$test = FALSE;

require_once('db.php');

class DbFile extends Db
{
    var $search_path;
    var $months;

    function DbFile()
    {
	
	$this->search_path[] = getcwd();
	if (is_dir(getcwd()."/lib"))
	{
	    $this->search_path[] = getcwd()."/lib";
	}

	$this->months = array('Jan','Feb','Mar','Apr','May','Jun','Jul','Aug','Sep','Oct','Nov','Dec');

    }

    function matches($month,$day)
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
    
    function look($month = -1, $day = -1)
    {
	if (-1 == $month or -1 == $day)
	{
	    $month = (int) date('n');
	    $day = (int) date('d');
	}
        $this->month = $month;
	$this->day = $day;
	
	
	foreach ($this->search_path as $search_path)
	{
	    $rc = $this->find_files($search_path);
	    
	    if (FALSE != $rc)
	    {
		$file_list = array_merge($file_list, $rc);
	    }
	}
	
	if (FALSE == $file_list)
	{
	    return (FALSE);
	}	
	
	foreach ($file_list as $f)
	{
	
	    $this->search_file($f);
	}
    }
    
    function search_file($file)
    {

	// The LORD searches all hearts and understands
	//	all the imaginations of the thoughts
	
	$f = fopen($file,'r');
	
	if (FALSE == $f)
	{
	    return;
	}

	while (!feof($f))
	{
	    $line = trim(fgets($f, 4096));    
	    $type = substr($line, 0, 1);
	    $natural_position = ftell($f);
	    if ('B' == $type || 'S' == $type)
	    {
    		if (eregi("^([BS])([0-9]{2})([0-9]{2})([0-9 ]{4}) ", $line, $regs))
		{
		    //print_r($regs);
		    $month = $regs[2];
		    $day = $regs[3];
		    $year = $regs[4];
		    if ('    ' == $regs[4])
		    {
			$year = 'NULL';
		    }
		    $text = substr($line, 10);
		    // sneak look at next line
		    $next_found = FALSE;
		    while (eregi("^".substr($line,0,9)."C", ($next_line = fgets($f, 4096)), $next_regs))
		    {
			$next_found = TRUE;
			$text .= " ".substr($next_line, 10);
		    }
		    
		    if (!$next_found)
		    {
			fseek($f,$natural_position);
		    }
		    
		    if ($this->matches($month,$day))
		    {	    
			$this->add_item($text, $type, $year, $month, $day);
		    }
		}
	    }
	    elseif ('R' == $type)
	    {
    		if (eregi("^([R])([0-9]{2})([0-9]{2})([0-9]{2})([0-9]{2}) ", $line, $regs))
		{
    		    //print_r($regs);sleep(5);
		    $b_month = $regs[2];
		    $b_day = $regs[3];
		    $e_month = $regs[4];
		    $e_day = $regs[5];
		    $text = substr($line, 10);
		    if ($this->matches_range($b_month,$b_day,$b_month,$b_day))
		    {	    
			$this->add_item($text, $type, FALSE, $b_month, $b_day,$e_month,$e_day);
		    }
		}
	    
	    }
	}
	
	fclose($f);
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
	
	return(FALSE);
	
    }
    
};


if ($test)
{
    $MyDbFile = new DbFile();
    
    $MyDbFile->look(0,0);
    $items = $MyDbFile->get_matches();
    print_r($items);
}

?>
