<?php

error_reporting(E_ALL); // for debugging

/*
 * CDAY Almanac 0.53
 * Copyright (c) 2003 by Andrew Ziem.  All rights reserved.
 * http://cday.sourceforge.net
 *
 * $Id: cday.php,v 1.26 2003/10/10 14:42:07 andrewziem Exp $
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

ob_start(); /* output buffering for XML */

require_once('db.php');
require_once('cday_cfg.php');
require_once('cday_global.php');


// get month, year, day from HTTP info, defaulting to today
if (array_key_exists('m',$_GET) and ereg("[0-9]{1,2}",$_GET['m']))
    $month = intval($_GET['m']);
else
    $month = intval(date('n'));

if (array_key_exists('d',$_GET) and ereg("[0-9]{1,2}",$_GET['d']))
    $day = intval($_GET['d']);
else
    $day = intval(date('j'));

if (array_key_exists('y',$_GET) and ereg("[0-9]{4}",$_GET['y']))
    $year = intval($_GET['y']);
else
    $year = intval(date('Y'));

/* Make UNIX timestamp for selected day */
$today = mktime(0,0,0,$month,$day,$year);

/* Initilize database */
if ('DB_PGSQL' == $cfg['db'])
{
    require_once('db_pgsql.php');

    $mydb = new DbPostgreSql($cfg['pgsql_connection']);
} else  if ('DB_MYSQL' == $cfg['db'])
{
    require_once('db_mysql.php');

    $mydb = new DbMySql($cfg['mysql_host'], $cfg['mysql_user'], $cfg['mysql_pass'], $cfg['mysql_file']);
    
} else if ('DB_FILE' == $cfg['db'])
{
    require_once('db_file.php');

    $mydb = new DbFile($cfg['file_path']);
} else
die("no matching database");



/* Display XML RSS or HTML? */
if (array_key_exists('xml', $_GET))
{
    $cfg['output'] = OUT_XML;
    show_xml_rss();
}
else
{
    ob_end_flush();
    show_html_full();
}


function show_html_full()
// Create full HTML page: everything between <HTML> and </HTML>.
{

    global $mydb;
    global $today;
    global $PHP_SELF;
    global $month, $day, $year;

?>
<HTML>
<HEAD>
 <TITLE>CDAY</TITLE>
 <?php
/* to do: internationalize here */
echo ("<META name=\"content-language\" content=\"en\">\n");

if (FALSE == $mydb->get_error()) 
{
    echo ("<META name=\"robots\" content=\"index,follow\">\n");
}
else
{
    echo ("<META name=\"robots\" content=\"noindex,nofollow\">\n");
}
 ?>
 
</HEAD>

<BODY>
<?php

echo "<P>CDAY Almanac</P>\n";

//echo "<P>Today is ".strftime("%c",$today). "</P>\n";
echo "<P>Today is ".date("l, F j, Y",$today). ".</P>\n";

if (FALSE != $mydb->get_error())
{
    echo ($mydb->get_error()."\n");
}
else
{
    if (!$mydb->look($month,$day,$year))
    {
	echo ("<P>Error: Cannot find events: ".$mydb->get_error()."</P>\n");	
    }
    
    $events_birthdays = $events_events = $events_reminders = $events_holidays = 0;
    
    // Holidays

    while (FALSE != ($event = $mydb->get_event('H')))
    {
	if (0 == $events_holidays)
	{
	    echo "<H3>".gettext("Holidays")."</H3>\n";    
	}
	$events_holidays++;
	echo ("<P>".$event['message']." </P>\n");
    }
    if ($events_holidays > 0)
    {
	echo "</P>\n";
    }
    
    $mydb->rewind();    
    
    // Birthdays
    
    while (FALSE != ($event = $mydb->get_event('B')))
    {
	if (0 == $events_birthdays)
	{
	    echo "<H3>".gettext("Birthdays")."</H3>\n";
	    echo "<P>";
	}
	if ($events_birthdays > 0)
	{
	    echo "<BR>";
	}
	$events_birthdays++;
	if (strpos($event['message'],',',0))
	{
	    $name = find_name($event['message']);
	    $description = substr($event['message'], strlen($name));
	}
	else
	{
	    $name = $event['message'];	
	    $description = FALSE;
	}
	
	echo (!empty($event['year']) ? $event['year'].' ' : '');
	echo (make_link_more_information($name));
	if (strlen($description)>1)
	{
	    echo ("$description");
	}
	echo ("\n");
    }
    if ($events_birthdays > 0)
    {
	echo "</P>\n";
    }
    
    $mydb->rewind();
    
    // Events
    
    while (FALSE != ($event = $mydb->get_event('S')))
    {
	if (0 == $events_events)
	{
	    echo "<H3>".gettext("Events")."</H3>\n";    
	    echo "<P>";
	}elseif ($events_events > 0)
	{
	    echo "<BR>";
	}
	
	$events_events++;
	echo ((!empty($event['year']) ? $event['year'].' ' : '').$event['message']."\n");
    }
    if ($events_events > 0)
    {
	echo "</P>\n";
    }
    
    $mydb->rewind();    
    
    // Reminders

    while (FALSE != ($event = $mydb->get_event('R')))
    {
	if (0 == $events_reminders)
	{
	    echo "<H3>".gettext("Reminders")."</H3>\n";    
	}
	$events_reminders++;
	echo ("<P>".$event['message']." </P>\n");
    }
    
}	

echo "<P>".gettext("That's all for today.")."</P>\n";

/* Yesterday, today, tomorrow navigation */
echo "<A href=\"cday.php?m=".date('n',$today - 24*60*60)."&d=".date('j',$today - 24*60*60)."&y=".date('Y',$today - 24*60*60)."\">&lt;&lt; ".gettext("Yesterday")."</A>\n";

if (date('Ymd',$today) != date('Ymd',time()))
{
    echo "<A href=\"cday.php\">".gettext("Today")."</A>\n";
}    
echo "<A href=\"cday.php?m=".date('n',$today + 25*60*60)."&d=".date('j',$today + 25*60*60)."&y=".date('Y',$today + 25*60*60)."\">".gettext("Tomorrow")." &gt;&gt;</A>\n";
// to do: remove tomorrow random, because one day there will be no tomorrow

// Jump to any day menu
echo ("<FORM method=\"get\" action=\"cday.php\">\n");
echo ("<SELECT name=\"m\" title=\"jump day\">\n");
for ($i = 1; $i <= 12; $i++)
{
    if ($i == $month)
    {
	$default = " SELECTED";
    }
    else
    {
	$default = "";
    }
    echo ("<OPTION value=\"$i\"$default>".date('M',mktime(0,0,0,$i,$day,$year))."</OPTION>\n");
}
echo ("</SELECT>\n");

echo ("<SELECT name=\"d\">\n");
for ($i = 1; $i <= 31; $i++)
{
    if ($i == $day)
    {
	$default = " SELECTED";
    }
    else
    {
	$default = "";
    }
    echo ("<OPTION value=\"$i\"$default>$i</OPTION>\n");
}
echo ("</SELECT>\n");

echo ("<INPUT type=\"submit\" value=\"Go\">\n");
echo ("</FORM>\n");

// Link to XML RSS (for news aggregators, Evolution, etc.)
echo ("<A href=\"$PHP_SELF?xml=rss\">XML(RSS)</A>\n");


// You're welcome to remove the copyright banner here when using CDAY on
// your web site, but it would be nice to send me a note and show
// me your site.

// NOTE: While this is open-source software and you have the author's
// blessing to remove his copyright banner for aesthetic purposes, you cannot
// legally claim copyright to this code.  You are bound by the restrictions
// of copyright law and the GNU General Public License.  Similar restrictions
// apply to the CDAY events libraries.

?>

<HR>
<EM><A href="http://cday.sourceforge.net/">CDAY Almanac</A> &copy; 2003 by Andrew Ziem.  All rights reserved.</EM>
</BODY>
</HTML>

<?php

} /* end of show_html() */

?>
