<?php

/* 
 * CDAY Almanac
 * Copyright (c) 2003 by Andrew Ziem.  All rights reserved.
 * http://cday.sourceforge.net
 *
 * $Id: db_xml.php,v 1.6 2003/09/21 05:10:34 andrewziem Exp $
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

if (preg_match('/db_xml.php/i', $_SERVER['PHP_SELF']))
{
    die('Do not access this page directly.');
}

$test_dbfile = FALSE;

require_once('db.php');

/* DbXML
 *  - reads XML from file (from local FS or HTTP)
 *  - writes XML to file or stdout
 */

class DbXml extends db
{
    var $output;
    var $fp;

    function DbXML()
    {
	$this->output = NULL;
	$this->fp = FALSE;
	$this->is_error = FALSE;
    }

    function set_output($file = NULL)
    /* If file is NULL, then echo to stdout. */
    /* If filename, then write to the named file. */
    {
	$this->output = $file;
	if (NULL != $this->output)
	{
	    $fp = fopen($this->output);
	    if (!$fp)
	    {
		$this->is_error = TRUE;
		$this->error_message = gettext("Unable to open file for writing");
		return FALSE;
	    }
	}

	return TRUE;

    }

    function look($month = FALSE, $day = FALSE, $year = FALSE)
    {

    }

    function write($s)
    {
	if (NULL == $this->output)
	{
	    echo ($s);
	}
	else
	{
	    fputs($fp, $s);
	}
    }

    function put_event_cdaylib($event)
    /* Write an event using cdaylib XML format */
    {
	// to do: CDAY PHP internal code does not handle multiple messages (multiple languages) per event
    
	if ('B' ==$event['type'])
	    $type = 'birthday';
	    elseif ('S' ==$event['type'])
	    $type = 'general';
	    elseif ('H' == $event['type'] || 'M' == $event['type'])
	    $type = 'holiday';
	    elseif ('R' == $event['type'])
	    $type = 'reminder';
	    else $type = 'unknown';

	if (is_numeric($event['year']))
	{
	    $year = $event['year'];
	}

	if (is_numeric($event['month']))
	{
	    $year = $event['month'];
	}
	
	if (is_numeric($event['day']))
	{
	    $year = $event['day'];
	}

	// Note: Either MM/DD/YYYY or moveable_feast is valid (only one). 
	
	if (!empty($event['moveable_feast']))
	{
	    $holiday = $event['moveable_feast'];
    	}
	
	// need htmlentities or htmlspecialchars()?
	$message = $event['message']; 
	
	$this->write("<event type=\"$type\">\n");

	if ($holiday)
	    $this->write(" <date holiday=\"$holiday\"/>");
	    else
	    {
		$this->write(" <date ");
		if ($day)
		    $this->write(" day=\"$day\" ");
		if ($month)
		    $this->write(" month=\"$month\" ");
		if ($year)
		    $this->write(" year=\"$year\" ");
		echo ("/>\n");
	    }

	if (!empty($event['lang']))
	{
	    $lang = $event['lang'];
	    $lang_ = " lang=\"".$event['lang']."\"";
    	}
	    
	$this->write(" <message$lang_>$message</message>\n");
	$this->write(" </event>\n");
    }
    
    
    function close()
    {
	$this->write(" </cdaylib>\n");	    
    }

}

?>
