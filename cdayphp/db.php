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


class Db
{
    var $is_error;
    var $error_message;
    var $month;
    var $day;
    var $items;
    var $items_position;
    
    function Db()
    {
	$this->is_error = FALSE;
	$this->items_position = 0;
    }
    
    function get_error()
    {
	if ($this->is_error)
	{
	    return ($this->error_message);
	}
	return (FALSE);
    }
    

    function add_item($text, $type, $year, $month, $day, $e_month = FALSE, $e_day = FALSE)
    {
	// "And which of you by being anxious can add one day to his span
	// 	of life?" -- Jesus, Matthew 6:27
	
	if ('B' == $type or 'S' == $type)
	{
	    $item = array('text' => $text, 'type' => $type, 'year' => $year, 'month' => $month, 'day' => $day);
	}
	elseif ('R' == $type)
	{
	    $item = array('text' => $text, 'type' => $type, 'b_month' => $month, 'b_day' => $day, 'e_month' => $e_month, 'e_day' => $e_day);		
	    //print_r($item);sleep(5);	    
	}
	$this->items[] = $item;	
    }
    
    function get_matches()
    {
	return ($this->items);
    }

    function get_match($type = 'all')
    {
        //echo "pos=".$this->items_position." count=".count($this->items)."\n";    
	for (;$this->items_position < count($this->items); $this->items_position++)
	{
	    //echo "type = ".$this->items[$this->items_position]['type']."\n";
	    if ($type == 'all' or $type == $this->items[$this->items_position]['type'])
	    {
		return ($this->items[$this->items_position++]);

	    }
	
	}
	return FALSE;
    }
    
    function rewind()
    {
	$this->items_position = 0;
    }
    



}


?>
