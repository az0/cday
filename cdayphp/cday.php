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


require_once('cfg.php');

// get month, year, day from HTTP info, defaulting to today
if (array_key_exists('m',$_GET) and ereg("[0-9]{1,2}",$_GET['m']))
{
    $month = (int) $_GET['m'];
}
else
{
    $month = (int) date('n');
}

if (array_key_exists('d',$_GET) and ereg("[0-9]{1,2}",$_GET['d']))
{
    $day = (int) $_GET['d'];
}
else
{
    $day = (int) date('j');
}

if (array_key_exists('y',$_GET) and ereg("[0-9]{4}",$_GET['y']))
{
    $year = (int) $_GET['y'];
}
else
{
    $year = (int) date('Y');
}

// make UNIX timestamp for selected day
$today = mktime(0,0,0,$month,$day,$year);


// initilize database
if (DB_PGSQL == $cfg['db'])
{
    require_once('db_pgsql.php');

    $mydb = new DbPostgreSql($cfg['pgsql_connection']);
}

if (DB_MYSQL == $cfg['db'])
{
    require_once('db_mysql.php');

    $mydb = new DbMySql($cfg['mysql_host'], $cfg['mysql_user'], $cfg['mysql_password'], $cfg['mysql_file']);
}    

function find_name($s)
{
    if (strstr($s, ','))
    {
	$n = substr($s,0, strlen($s)-strlen(strstr($s, ',')));
        if (strstr(substr(strstr($s,','),0,5), 'Jr.'))
	{
	    return ($n.", Jr.");
	}
        if (strstr(substr(strstr($s,','),0,5), 'Sr.'))
	{
	    return ($n.", Sr.");
	}
	
	
	return ($n);
    
    }
    elseif (strstr($s, '.'))
    {
	return(substr($s,0, strlen($s)-strlen(strstr($s, '.'))));    
    }
    

	return ($s);
    
}


?>
<HTML>
<!-- CDAY copyright (c) 2003 by Andrew Ziem -->
<!-- 

    Are you saved?  It's not a matter of being good, not sinning, or going
    to church.  Are you saved?  God says in order to go to Heaven,
    you must be born again (John 3:7).  God's Bible describes the plan of 
    becoming born again.  It's sort of a story.
    
    It started a long time ago.  God made everything, and as you may know,
    "it was good."  But before long, things took a turn for the worse.
    God created Lucifer, a beautiful and talented angel, to be the leader
    of other angels who worshiped God.  Lucifer grew mad (i.e. insane), and 
    believed he himself was like God.  Lucifer was beautiful, but--well--
    he wasn't.  In a little battle for God, God cast Lucifer from Heaven.  
    Since then, Lucifer has been trying to get revenge against God.
    
    Still a long time ago but after the battle, God created a man and woman 
    in love. He created a beautiful place for them to live forever.  
    Spiritually, they were His beloved bride.  God was their sun and source
    of life. It was Lucifer's dirty chance.  He couldn't defeat God, but 
    Lucifer could break God's heart.  Using deceit, Lucifer tempted the man 
    and the woman.  He convinced them to trade God's inheritance of eternal 
    life for a gilded fruit.  They disobeyed God.  They prostituted themselves
    for crap.
    
    It was the man and woman's choice.  God was now obligated to fulfill
    the consequences.  God is loving, but He is also righteous.  That means
    He has two different (but not conflicting) natures.  He loved the man
    and woman, but He hated their disobedience.  He cast them out of the
    beautiful place.
    
    The part where you come in is that you're these people's super-great-
    grand-child.  You inherited their sinful nature and their natural
    separation from God.  
    
    But that's not the end.  God wins.
    
    Thousands of years later after the fall, God turned the tables.  He had 
    it planned all along.  What Lucifer has took--our cleanliness and direct relationship
    with God who loves us--God has redeemed.  God is a redeeming God.  He
    takes broken things and makes them better than before, but there was
    a great price to pay to redeem all of mankind.  Mankind's sin was heavy.
    The price was blood.  The payment was God's precious son, Jesus.
    
    Jesus was born a real person, like you.  He grew up not too much different
    than you.  He was tempted in every way, like you.  Still, He was God's
    son, and completely God, even in a human body.  He didn't sin.  Not once.
    His perfection was unique, so He one to pay mankind's debt of sin.  Though
    innocent, He convicted as a criminal.  Like a criminal, He was condemned
    to die, and He did.
    
    Lucifer probably was having a party at this point.
    
    When Jesus died, His perfect sacrifice made the debt of mankind's  sin.  
    Oh, and what really spited Lucifer and provided proof of God's divine
    genealogy is that Jesus rose from the dead.  (If you can raise yourself
    from the dead, don't read any further.)  That almost raps everything up.
    
    So far, mankind has a scapegoat to cancel sin.  What a relief!  Lucifer
    is mad again. But, the books aren't closed yet.
    
    To apply God's sacrifice to your sin, you have to be born again. 
    Remember, the natural birth includes sinful nature inherited from
    the first man and woman, your super-great-grandparents, so you have to
    do that birth over again.  You don't need your mom for this.  She would
    just give you a funny look.  You must be born again spiritually.
    
    Now, to be saved, that is pardoned from the crime of sin, you must believe Jesus
    (Acts 16:30).  This implies you have to stop trying to be morally
    perfect to save yourself.  Being morally perfect won't save you.  Going
    to church won't save you.  God knows that, and frankly, it makes you 
    seem silly.  Stop.  Believe in Jesus' perfection and its basis to 
    save you.  If your faith needs a little brick and mortar, remember Jesus
    rose from the dead.  It's both a fact and a miracle, a confirmation of 
    Jesus' identity.
    
    Good, you're forgiven.  (Sigh.) 

    You were just born again, so no matter what your driver's license says,
    you are a spiritual toddler.  You've got to grow, and fast!   Say hello 
    to your estranged family: your father God and your brother Jesus.  You can
    do so by praying.  They are listening.  
            
    Listen to God.  God speaks to you through His Word which is the Bible.
    Read the Bible, and God will speak to you.  Do you have a Bible?  Go
    get one.  They're easy to find.
    
    Then, speak for God.  Be God's witness for others, and tell them about
    him. You might as well, you've been reading this for five minutes.
    
    Finally, encourage your spiritual brothers and sisters--and be encouraged--
    by meeting with them. Don't be a Lone Ranger Christian.  It doesn't work.  
    Find others who believe in the Bible.
    
    One last thing.  You're invited to a really great wedding feast, and it's
    your marriage.  Believers and God will reunite when Christ returns and
    really smites Lucifer for the last time.  There will be a big party.
    Don't be late.
        
    
-->
    
<HEAD>
 <TITLE>CDAY</TITLE>
 <?php
// to do: internationalize here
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

    while (FALSE != ($event = $mydb->get_match('H')))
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
    
    while (FALSE != ($event = $mydb->get_match('B')))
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
	
	echo ($event['year']." ");
	echo ("<A href=\"http://www.wikipedia.org/w/wiki.phtml?search=".urlencode($name)."\" target=\"_blank\">$name</A>");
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
    
    while (FALSE != ($event = $mydb->get_match('S')))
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
	echo ($event['year']." ".$event['message']."\n");
    }
    if ($events_events > 0)
    {
	echo "</P>\n";
    }
    
    $mydb->rewind();    

    while (FALSE != ($event = $mydb->get_match('R')))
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

// begin yesterday/tomorrow navigation
echo "<A href=\"cday.php?m=".date('n',$today - 24*60*60)."&d=".date('j',$today - 24*60*60)."&y=".date('Y',$today - 24*60*60)."\">&lt;&lt; ".gettext("Yesterday")."</A>\n";

if (date('Ymd',$today) != date('Ymd',time()))
{
    echo "<A href=\"cday.php\">".gettext("Today")."</A>\n";
}    
echo "<A href=\"cday.php?m=".date('n',$today + 24*60*60)."&d=".date('j',$today + 24*60*60)."&y=".date('Y',$today + 24*60*60)."\">".gettext("Tomorrow")." &gt;&gt;</A>\n";
// to do: remove tomorrow random, because one day there will be no tomorrow

// begin jump menu
echo ("<FORM methood=\"get\" action=\"cday.php\">\n");
echo ("<SELECT name=\"m\" title=\"jump day\">\n");
echo ("<!-- $month -->");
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

include('banners.php');

?>

<HR>
<EM><A href="http://cday.sourceforge.net/">CDAY Almanac</A> &copy; 2003 by Andrew Ziem.</EM>
</BODY>
</HTML>