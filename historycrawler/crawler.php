
<?php
// to do: scan slower
// to do: obey robots.txt
// to do: register URL exceptions (blocking)
// to do: block media types


require_once('historycrawler.php');

function url_nice($url)
{
    $url_parts = parse_url($url);

    /* process only http and https */    
    if (!($url_parts['scheme'] == 'http' || $url_parts['scheme'] == 'https'))
    {
//	echo ("rejecint $url for nice\n");
	return $url;
    }


    if (empty($url_parts['path']))
    {
	$url_parts['path'] = '/';
    }
   
    $new_url = $url_parts['scheme']."://";

    if (!empty($url_parts['username']))
    {
	$new_url .= $url_parts['username'];
	if (!empty($url_parts['password']))
	{
	 	$new_url .= ":".$url_parts['username'];
	}
	$new_url .= "@";
    }
    
    $new_url .= $url_parts['host'].$url_parts['path'].$url_parts['query'];
    
//    print_r($url_parts);

    return ($new_url);
   

}

function http_fetch($url)
{
    /* reject non-http */
    $url_parts = parse_url($url);
    
    if ($url_parts['scheme'] != 'http')
    {
	return FALSE;
    }
    
    /* open */

    $f = @fopen($url, 'r');
    if (!$f)
    {
	return FALSE;
    }
    
    
    while ($line = fgets($f))
    {
	$file .= $line;
    }
    // no: fclose(f);
    return $file;
}

function http_fetch2($url)
{
    $url_parts = parse_url($url);
    
    if ($url_parts['scheme'] != 'http')
    {
	return FALSE;
    }
    if (empty($url_parts['port']))
    {
      $url_parts['port'] = 80;
    }
    
    echo ("connecting to ".$url_parts['host']." ".$url_parts['port']."\n");
    $f = fsockopen($url_parts['host'], $url_parts['port']);
    if (!$f)
	return FALSE;
    echo("GET ".$url_parts['path']." HTTP/1.0\n");
    echo("Host: ".$url_parts['host']."\n");
    echo("User-Agent: HistoryCrawler\n");    
    echo("\n");        
	
    fputs($f, "GET ".$url_parts['path']." HTTP/1.0\x0D\x0A");
    fputs($f, "Host: ".$url_parts['host']."\x0D\0A");
    fputs($f, "User-Agent: HistoryCrawler\x0D\0A");    
    fputs($f, "\x0D\0A");        
/*
    fputs($f, "GET ".$url_parts['path']." HTTP/1.0\r");
    fputs($f, "Host: ".$url_parts['host']."\r");
    fputs($f, "User-Agent: HistoryCrawler\r");    
    fputs($f, "\r");        
*/


/*    while ($line = fgets($f))
    {
	$file .= $line;
	echo ("line=$line\n");
    }*/
    while (!feof($f))
    {
	$line = fgets($f, 4000);
	$file .= $line;
	echo ("line=$line\n");
	
    }
    fclose($f);
    return $file;
	



}

require_once('other.php');

function absolute_url($context_url, $relative_url)
{
    /* is URL already absolute? */
    
    $relative_url_parts = parse_url($relative_url);
    
    if (!empty($relative_url_parts['scheme']))
    {
	return ($relative_url);
    }
    
    /* merge relative URLs */
    
    $context_url = url_nice($context_url);
    
    $new_url = make_abs($relative_url, $context_url);
    
//    echo ("$relative_url + $context_url = $new_url\n");
    
    return $new_url;

    $copy_parts = array('scheme', 'host', 'port', 'user', 'pass');

    $context_url_parts = parse_url($context_url);

    
//    print_r($relative_url_parts);
//    print_r($context_url_parts);
    

    foreach ($copy_parts as $copy_part)
    {
        if (empty($relative_url_parts[$copy_part]))
        {
		$relative_url_parts[$copy_part] = $context_url_parts[$copy_part];
		//echo "relative_url_parts[$copy_part] = ".$relative_url_parts[$copy_part]."\n";
	}
    }
    if (empty($context_url_parts['path']))
    $context_url_parts['path'] = '/';
//    echo ("context_url_parts[path] = ".$context_url_parts['path']."\n");
//    echo ("relative_url_parts[path] = ".$relative_url_parts['path']."\n");
    $relative_url_parts['path'] = resolvePath($context_url_parts['path'], $relative_url_parts['path']);
    if  (preg_match("|^//|", $relative_url_parts['path']))
    {
	 $relative_url_parts['path'] = substr($relative_url_parts['path'], 1);
    }
//    echo ("relative_url_parts[path] = ".$relative_url_parts['path']."\n");    
/*    
    echo ("real path (".$relative_url_parts['path'].")=  ".realpath($relative_url_parts['path'])."\n");
    $bigurl = $context_url_parts['path'].$relative_url_parts['path'];
    echo ("real path ($bigurl)=  ".realpath($bigurl)."\n");
    $bigurl = $context_url."/".$relative_url_parts['path'];
    echo ("real path ($bigurl)=  ".realpath($bigurl)."\n");
*/    
    
    //$relative_url_parts[$path] = realpath($relative_url_parts[$path]);


    // to do: partial path, ..
    
    $new_url = $relative_url_parts['scheme']."://";
    
    if (!empty($relative_url_parts['username']))
    {
	$new_url .= $relative_url_parts['username'];
	if (!empty($relative_url_parts['password']))
	{
	 	$new_url .= ":".$relative_url_parts['username'];
	}
	$new_url .= "@";
    }
    
    $new_url .= $relative_url_parts['host'].$relative_url_parts['path'].$relative_url_parts['query'];
    
    return ($new_url);


}

function scan_links($file, $url)
{
    /* find A hrefs */
    $rc = preg_match_all("/<.*href=\"?([^\">]{1,})\"?.*>/i", $file, $matches);
    
    //echo "rc = $rc\n";
    

    sleep(1);
    $existing_url_parts = parse_url($newlink);
    foreach ($matches[1] as $newlink)
    {
	if (!preg_match('/^#/', $newlink))
	{
	    $links[] = absolute_url($url, $newlink);
	}
    }
    
    //print_r($links);
    
    preg_match_all ("/(<([\w]+)[^>]*>)(.*)(<\/\\2>)/", $file, $matches);
    
//    print_r($matches);    
    
        
    /* find links in text */
    // to do
    
    /* distill */
    // to do
    
    return $links;

}

class links_database
/* manages collections of URLs */
{
    var $links;
    var $preg_url_block;
    var $preg_mime_block; /* to be implemented */
    
    
    function exists($url)
    {
	return (array_key_exists($url, $this->links));
    }
    
    function add($url, $depth)
    {
	if ($pos = strrpos($url, '#'))
	{
	    /* strip # stuff */
	    $url[$pos] = '\x00';
	}
	
	if (preg_match('/^#/', $url))
	{
	    /* ignore simple #ANCHOR links */
	    return FALSE;
	}
	
	if (is_array($this->preg_url_block))
	{
	    foreach ($this->preg_url_block as $pub)
	    {
		/* does URL match a list of Perl regular expressions? */
		if (preg_match($pub, $url))
		{
		    return FALSE;
		}
	    }
	}
	
    
	if (preg_match('/^http/', $url) && !$this->exists($url))
	{
	    $this->links[$url]['status'] = 'new';
	    $this->links[$url]['depth'] = $depth;	
	}
    }
    
    
    function block_url_preg($preg)
    /* blocks URLs matching a Perl regular expression */
    {
        $this->preg_url_block[] = $preg;
    }
    
    function get()
    {
	foreach ($this->links as $key => $link)
	{
	    if ('new'==$link['status'])
	    {
		return $key;
	    }
	}
	return FALSE;
    }
    
    function mark_done($url)
    {
	$this->links[$url]['status'] = 'done';    
    }
    
    function mark_bad($url)
    {
	$this->links[$url]['status'] = 'bad';
    
    }


}


function crawl($url, $current_depth, $max_depth, &$links, $invocations)
{
   $url = url_nice($url);
   if ($current_depth < $max_depth )
   {  
        //echo ("fetching $url\n");
	$file = http_fetch($url);
	if ($file)
	{
	    if (array_key_exists('invoke_on_contents', $invocations))
	    {		
		call_user_func($invocations['invoke_on_contents'], $file, $url);
	    }
	
	    $new_links = scan_links($file, $url);

	    $links->mark_done($url);
	    if ($new_links)
	    {
		foreach ($new_links as $new_link)
		{
		    $links->add(url_nice($new_link), $current_depth);
		}	   
	    }
	}
	else
	{
	    $links->mark_bad($url);
	}

	while ($new_url = $links->get())
	{
	    crawl($new_url, $current_depth, $max_depth, $links, $invocations);
	}
   }	
   else
   {
	echo("max depth\n");
   }
   
}


$links = new links_database();
$links->block_url_preg('|\.ico$|');											
if (!$links)
{
    echo ("cannot init links\n");
}
$invocations = array('invoke_on_contents'=>'scan_html');
crawl("http://localhost", 0, 10, $links, $invocations);

/*
$file = http_fetch("http://127.0.0.1");
$links = scan_links($file, "http://localhost/");
echo ("LINKS\n");
print_r($links);

foreach ($links as $link)
{
    $file = http_fetch($link);
    if ($file)
    {
        $links = scan_links($file, $link);
	echo ("LINKS from $link\n");
	print_r($links);
	
    }

}
*/

class find_leads_google
/* queries Google to find leads regarding a topic */
{
    var $links;
    var $keywords_list;
    var $max_depth;
    
    function find_leads_google()
    /* constructor */
    {
	$this->max_depth = 20;
	$links = new links_database();
	$links->block_url_preg('|google.com/webhp|');
	$links->block_url_preg('|q=related:|');	
	$links->block_url_preg('|/ads/|');		
	$links->block_url_preg('|google(.*)/advanced_search/|');			
	$links->block_url_preg('|google(.*)/preferenc|');				
	$links->block_url_preg('|google(.*)/language_tools|');					
	$links->block_url_preg('|google(.*)/help/|');						
	$links->block_url_preg('|images.google|');							
	$links->block_url_preg('|\.jpg$|');								
	$links->block_url_preg('|\.png$|');									
	$links->block_url_preg('|\.gif$|');										
	$links->block_url_preg('|\.ico$|');											
    }

    function add_keywords($keywords)
    /* an array of keywords, if plural (used together); string, if singular */
    {
	$this->keywords_list[] = $keywords;
    }
    
    function set_max_depth($max_depth)
    {
	$this->max_depth = $max_depth;
    }
    
    function find_leads()
    {
    
	
    
    }
} /* class find_leads_google */    

?>