<?php

/* 
 * CDAY Almanac
 * Copyright (c) 2003 by Andrew Ziem.  All rights reserved.
 * http://cday.sourceforge.net
 *
 * $Id: calendar.php,v 1.5 2003/10/10 14:42:07 andrewziem Exp $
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


// Set to TRUE to validate integrity of functions.  Then run from
// command line, like 
//  $ /usr/bin/php calendar.php
$test_calendar = FALSE;

// The golden number is associated between the moon's phases and a year.
// Returns a number between 1 and 19.
function Gregorian_golden_number($year)
{
    //echo "$year % 19 = ".($year % 19)." + 1 = ".($year % 19 + 1)."\n";
    return (($year % 19) + 1);
}

// Epact is a measure of the age of the moon on a particular year.
// Returns an integer of only 19 possibilities, most numbers between 
// 1 and 30.
function Gregorian_epact($year)
{
  $julian_epact = (11 * (Gregorian_golden_number($year) - 1)) % 30;
  $funny_century = substr($year,0,2) + 1;
  $e = $julian_epact -  floor((3 * $funny_century) / 4);
  $e = $e + floor((8 * $funny_century + 5)/25);
  
  $e += 8;
  if ($e > 30)
  {
    $e -= 30;
  }
  if ($e < 1)
  {
    $e += 30;
  }
  
  return ($e);
}

// The Paschal full moon is a full moon preceeding Easter.
// The function returns UNIX time.
function Paschal_full_moon($year)
{
    $e = Gregorian_epact($year);
    if (1 > $e or $e > 30)
    {
	return(FALSE);
    }
    
    if (25 == $e)
    {
       if (Gregorian_golden_number($year) > 11)
       {
	    $pfm = mktime(0,0,0,4,17,$year);           
       }
       else
       {
	    $pfm = mktime(0,0,0,4,18,$year);                  
       }
    } 
    else if (24 == $e)
    {
	$pfm = mktime(0,0,0,4,18,$year);    
    } 
    else if (1 < $e and $e < 23)
    {
	$april_13 = mktime(0,0,0,4,13,$year);
	$pfm = $april_13 - $e;
    }
    else
    if (26 <= $e and $e <= 30)
    {
	$april_18 = mktime(0,0,0,4,18,$year);	
	$pfm = $april_18 - $e;
    }
    
    return ($pfm);
}

// Easter is the anniversary of the Resurrection of the Lord Jesus Christ.
// This is the common reckoning of the western church (not Greek), which
// uses the Gregorian calendar.
// Returns array time.
function Gregorian_Easter($year)
{
    $g = $year % 19;
    $c = floor($year / 100);
//    $h = 23 - Gregorian_epact($year) % 30;
  $h =   ($c - floor($c/4) - floor((($c*8)+13)/25)+(19*$g)+15) % 30;
    $i = $h - (floor($h/28)*(1 - floor(29/($h+1)) * floor((21-$g)/11)));
    $j = ($year + floor($year/4)+$i+2-$c+floor($c/4)) % 7;
//    $j = (int)date('w',Paschal_full_moon($year));
    $l = $i - $j;
    if (-6 > $l or $l > 28)
    {
	// sanity check
	return (FALSE);
    }
    $em = 3 + floor(($l+40)/44);
    $ed = $l + 28 - 31 * floor($em/4);
    
    return array('year' => $year, 'month' => $em, 'day' => $ed);
    

}


// Returns age of moon in days (1-29).
// References John Horton Conway and <http://www.faq.org>.
function moon_age($year, $month, $day)
{
    if (!checkdate($month,$day,$year))
    {
	return(FALSE);
    }

    if (1900 < $year and $year < 2000)
    {
        $a = ($year - 1900) % 19;    	
    }
    else
    if (2000 < $year and $year < 2100)
    {
        $a = ($year - 2000) % 19;    
    }
    else return(FALSE);
    
    if ($a > 9)
    {
        $a -= 19;
    }

    if (!(-9 < $a and $a < 9))
    {
	echo "sanity error -9 to 9\n";	
	return(FALSE);	
    }
    
    $a *= 11;
    $a %= 30; 
    if (!(-29 < $a and $a < 29))
    {
	echo "moon: sanity error -29 to 29: $a\n";	
	return(FALSE);
    }
    
    $a += $day;
    if (1 == $month)
    {
	$a += 3;
    } elseif (2 == $month)
    {
	$a += 4;
    }
    else
    {
	$a += $month;
    }
    
    // 
    if ($year > 2000)
    {
	$a -= 8.3;
    }
    else
    {
	$a -= 4;
    }

    // "reduce modulo 30 to get a number between 0 and 29
    $a %= 30;
    if (!(0 <= $a and $a <= 29))
    {
	echo "sanity error 0 to 29: $a\n";	
	return (FALSE);

    }
    
    return ($a);
}

function is_moveable_feast_today($feastname, $year, $month, $day)
{
/*
MEASTER   Easter, the anniversary of the Resurrection of Jesus Christ
MASHWEDN  Ash Wednesday, first day of Lent
MLENT     Lent
MGOODFRI  Good Friday
MPALMSUN  Palm Sunday
*/
    $feast_ymd['month'] = -1;
    $feast_ymd['day'] = -1;

    if ('EASTER' == $feastname)
    {
	$feast_ymd = Gregorian_Easter($year);
    }
    else if ('ASHWEDN' == $feastname)    
    {
	
    }
    else
    {
	return FALSE;
    }
    return $month == $feast_ymd['month'] and $day == $feast_ymd['day'];
    
}


// validates integrity of functions
if ($test_calendar)
{

    if (14 ==  moon_age(1944, 06, 6)) // D-day
    {
        echo "d-day (1944-6-6): works (14)\n";
    }
    else
    {
        echo "d-day (1944-6-6): broken (!14)\n";    
    }

    
    $rc = moon_age(date('Y'),date('m'),date('d'));
    echo "today is ".date('Y-m-d').":$rc\n";

    echo ("Gregorian_epact(1992) = ".Gregorian_epact(1992)." ");
    if (25 == Gregorian_epact(1992))
    {
	echo ("ok\n");
    }
    else
    {
	echo ("oops!\n");
    }
    
    $pfm = date('Y-m-d',Paschal_full_moon(1992));
    echo ("Paschal_full_moon(1992) = $pfm ");    
    if ('1992-04-17' == $pfm)
    {
	echo ("ok\n");
    }
    else
    {
	echo ("oops!\n");
    }
    
    $ge = date('Y-m-d',Gregorian_Easter(1992));
    echo ("Gregorian_Easter(1992) = $ge ");    
    if ('1992-04-19' == $ge)
    {
	echo ("ok\n");
    }
    else
    {
	echo ("oops!\n");
    }
    echo ("\n");
    
    
    
}


?> 