<?php

$months_full[]= "January";
$months_full[]= "February";
$months_full[]= "March";
$months_full[]= "April";
$months_full[]= "May";
$months_full[]= "June";
$months_full[]= "July";
$months_full[]= "August";
$months_full[]= "September";
$months_full[]= "October";
$months_full[]= "November";
$months_full[]= "December";

foreach ($months_full as $month_full)
{
    $m_s = substr($month_full, 0, 3);
    $months_short[] = $m_s;
}


class scanner_history
{
    var $preg_date;

    function add_preg_date($preg, $year, $month, $day)
    {
	$preg_date = array('preg' => $preg, 'year' => $year, 'month' => $month, 'day' => $day);
	$this->preg_date[] = $preg_date;
    }
    
    function add_preg_dates()
    {
        /* eg: Jan 1, 2003 */
	/* eg: Jan. 1, 2003 */
	/* eg: January 1, 2003 */
	/* eg: January 1, 81 */	
	$this->add_preg_date('/(jan|feb|mar|apr|may|jun|jul|aug|sep|oct|dec)\w*\s*(\d{1,2})[^\d]{1,20}(\d{2,4})/i', 3, 1, 2);
	
	/* eg: 01 Jan 2003 */
	/* eg: 01/Jan/2003 */	
	$this->add_preg_date('/(\d{1,2})[^\d]{0,10}(jan|feb|mar|apr|may|jun|jul|aug|sep|oct|dec)[^\d]{0,10}(\d{2,4})/i', 3, 2, 1);	
	
	/* eg: 31/12/2003 */
	/* eg: 12/31/2003 */	
//	$this->add_preg_date('|(\d{1,2})[^\d]{0,10}(\d{1,2})[^\d]{0,10}(\d{2,4})|i', 3,0, 0);	
    }
    
    function scan_text($text)
    {

	if (is_array($text))
	{
	    //print_r($text);	
	    foreach ($text as $t)
	    {
		if (is_string($t))
		    $text2 .= $t;
		    else print_r($t);

	    }
	    $text = $text2;
	    unset($text2);
	}
	
	if (!is_string($text))
	{
	    return FALSE;
	}
    
	if (is_array($this->preg_date))
	{
	    foreach ($this->preg_date as $pd)
	    {
		echo ($pd['preg']."\n");
		if (preg_match_all($pd['preg'], $text, $matches))
		{
		    echo ("match:". $matches[0]."\n");
		}
	    }
	}	
    
    }
}


function scan_html($html, $url)
{
//    echo ("scan_html(x, $url)\n");

    // scan only body
    global $months_full;
    global $months_short;    
    
    
    if (!is_integer($context_size))
    {
	$context_size = 25;
    }
    
    
//    echo "scanning $url\n";
    foreach ($months_full as $month_full)
    {
        /* eg: January 1, 2003 */
        /* eg: January 1, 99 */
	if (preg_match_all("/(.{0,$context_size})\s*$month_full (\d+), (\d{2,})\s*(.{0,$context_size})/i", $html, $matches))
	{
//              print_r($matches);
	}
	
	/* eg: 1 January 2003 */
	/* eg: 1 January 99 */	
	if (preg_match_all ("/(.{0,$context_size})\s*(\d{1,2}) ($month_full) (\d{2,})\s(.{0,$context_size})/i", $html, $matches))
	{
		print_r($matches);	
	}
	
    }
    foreach ($months_short as $month_short)
    {
    
	/* eg: 01-Feb-2003 */
	/* eg: 10-Feb-2003 */
	/* eg: 1-Feb-99 */	
	if (preg_match_all ("|(\d{1,2})[-/]$month_short[-/](\d{2,})|i", $html, $matches))
	{
//		print_r($matches);	
	}
    }	
    
}



$html = "<html>\n".
"<body>\n".
"I was born January 1, 2003. pattern 1a\n".
"I was born January 1, 99. pattern 1b\n".
"Don't be fooled it's not 13 January 2003 pattern 2a\n".
"After the stary eyed child rose he found the calendar said 15 January 99 pattern 2b\n".
"Jan., 1 2003 pattern 3a\n".
"Jan, 1 2003 pattern 3b\n".
"Jan., 1 99 pattern 3c\n".
"Jan, 1 99 pattern 3d\n".
"</body>\n".
"</html>\n";

//scan_html($html, "http://doesnotexist");


/* test */
$text = file('sampledata/netbsd.html');
$scanner = new scanner_history();
$scanner->add_preg_dates();
$scanner->scan_text($text);


?>
