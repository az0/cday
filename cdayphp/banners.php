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


require_once('cday_cfg.php');

// NOTE: language is spelled language not langauge

// "Therefore its name was called Ba'bel, because there the LORD
// confused the language of all the earth; and from there the LORD
// scattered them abroad over the face of all the earth."
// -- Genesis 1:9


function language_matches($l, $languages_array)
{
    
    // if array, recurse as string
    if (is_array($l))
    {
	foreach($l as $l1)
	{
	    if (language_matches($l1, $languages_array))
	    {
		return(TRUE);
	    }
	}
	return(FALSE);
    }
    
    //cho "checking $l";
    
    if (in_array($l, $languages_array))
    {
	//echo "<P>$l matches</P>";
	return(TRUE);
    }

    // could guess language using reverse domain lookup    
    
    return (FALSE);


}


function show_banner_html()
{
    global $cfg;

// default language
$languages = $cfg['default_language'];

// check HTTP headers for language
if (array_key_exists('HTTP_ACCEPT_LANGUAGE',$_SERVER))
{
    $languages = $_SERVER['HTTP_ACCEPT_LANGUAGE'];
}

// if no language, set it
if (empty($languages))
{
    $languages = 'en';
}


// to do: could also create system for user specifying language and keep it in a cookie

$languages_array = explode(',',$languages);

// remove country specifier from language code
if (is_array($languages_array))
{
    foreach ($languages_array as $key => $language)
    {
        if (strstr($language,'-'))
        {
    	    $e = explode('-',$language);
	    $languages_array[$key] = $e[0];
        }
	$languages_array[$key] = trim($languages_array[$key]);	
    }
}
else
{
    $e = explode('-',$languages_array);
    $languages_array = $e[0];

}



// Language codes are ISO 639-2

if (language_matches(array('dut','nld','nl'),$languages_array ))
{
//  dut   ISO 639-2 
//  nld   ISO 639-2     
//  nl    ISO 639-1, used by Netscape 4
//  nl-BE used by Netscape 4

	$banners[]="<a href=\"http://ChristianAnswers.Net/dutch/gospel/dutch1.html\"><img src=\"http://ChristianAnswers.Net/dutch/gospel/button-jezuschristus.gif\" width=\"125\" height=\"50\" border=\"0\" alt=\"Is Jezus Christus het antwoord op uw vraag?\"></a> ";
	$banners[]="<a href=\"http://ChristianAnswers.Net/dutch/paradise/noentry-dutch.html\"><img src=\"http://ChristianAnswers.Net/dutch/paradise/no-entry-dutch.gif\" width=\"97\" height=\"61\" border=\"0\" alt=\"Gaat niet naar binnen\"></a>";
}

if (language_matches(array('ger','deu','de'),$languages_array))
{
// ger ISO 639-2 
// deu ISO 639-2
// de  ISO 639-1 used by Netscape 4
	$banners[]="<a href=\"http://ChristianAnswers.Net/german/gospel\"><img src=\"http://ChristianAnswers.Net/german/gospel/jesus-antwort.gif\" width=\"125\" height=\"50\" border=\"0\" alt=\"Ist Jesus die Antwort auf Deine Fragen?\"></a>";
	$banners[]="<a href=\"http://ChristianAnswers.Net/german/paradise/noentry-german.html\"><img src=\"http://ChristianAnswers.Net/german/paradise/button-zutrittverboten.gif\" width=\"97\" height=\"61\" border=\"0\" alt=\"Zutritt Verboten\"></a>";
}	

if (language_matches(array('ita','it'),$languages_array))
{
// ita ISO 639-2
// it  ISO 639-1 used by Netscape 4
	$banners[]="<a href=\"http://ChristianAnswers.Net/italian/gospel/ital1.html\"><img src=\"http://ChristianAnswers.Net/italian/gospel/but-gesucristo.gif\" width=\"125\" height=\"50\" border=\"0\" alt=\"Gesù Cristo è la risposta alle tue domande?\"></a>";
}

if (language_matches('pt',$languages_array))
{
//  'por' ISO 639-2
//  'pt'  ISO 639-1 used by Netscape 4
	$banners[]="<a href=\"http://ChristianAnswers.Net/portuguese/gospel/\"><img src=\"http://ChristianAnswers.Net/portuguese/gospel/btn-gospel-portuguese.gif\" width=\"125\" height=\"50\" border=\"0\" alt=\"Jesus Cristo é a resposta para suas perguntas?\"></a>";
}	

if (language_matches(array('es','ex'),$languages_array))
{
// 'spa' ISO 639-2
// 'es'  ISO 639-1 used by Netscape 4
// 'ex'  used by Netscape 4
	$banners[]="<a href=\"http://ChristianAnswers.Net/spanish/gospel/span1.html\"><img src=\"http://ChristianAnswers.Net/spanish/gospel/gospel-spanish.gif\" width=\"125\" height=\"50\" border=\"0\" alt=\"¿Es Jesucristo la respuesta a sus preguntas?\"></a>";
	$banners[]="<a href=\"http://ChristianAnswers.Net/spanish/paradise/noentry-spanish.html\"><img src=\"http://ChristianAnswers.Net/spanish/paradise/no-entrada.gif\" width=\"97\" height=\"61\" border=\"0\" alt=\"No Entrada\"></a>";

}


if (language_matches(array('eng','en'),$languages_array) or empty($banners))
{
// 'eng' ISO 639-2
// 'en'  ISO 639-1 used by Netscape 4
$banners[]="<a href=\"http://ChristianAnswers.Net/gospel/\"><img src=\"http://ChristianAnswers.Net/gospel/gospel.gif\" width=\"125\" height=\"50\" border=\"0\" alt=\"Is Jesus Christ the answer to your questions?\"></a>";
$banners[]="<a href=\"http://ChristianAnswers.Net/jesus/\"><img src=\"http://ChristianAnswers.Net/jesus/btn-jesus.jpg\" width=\"125\" height=\"50\" border=\"0\" alt=\"Jesus Christ: His Identity, Life, Death & Resurrection\"></a>";
$banners[]="<a href=\"http://ChristianAnswers.Net/gospel/noentry.html\"><img src=\"http://ChristianAnswers.Net/gospel/do-not-click.jpg\" width=\"97\" height=\"62\" border=\"0\" alt=\"Do Not Enter\"></a>";
}


// seed random
srand($month+$day+$year);

$banner = $banners[array_rand($banners)];

echo("<P><CENTER>$banner</CENTER></P>");		
		
/*		
 
	  <a href="http://ChristianAnswers.Net/italian/paradise/noentry-italian.html"><img
          src="http://ChristianAnswers.Net/italian/paradise/vietato-l-accesso.gif" width="97" height="61"
          border="0" alt="Vietato l'accesso..."></a>
	  
	  <a href="http://ChristianAnswers.Net/portuguese/gospel/noentry-portuguese.html"><img
          src="http://ChristianAnswers.Net/portuguese/do-not-click-portuguese.jpg" width="97" height="62"
          border="0" alt="Área proibida Não entre..."></a> 
	  
	  
*/
}

?>	  