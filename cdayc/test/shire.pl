
use Shire;

my $shiredate = Date::Tolkien::Shire->new(time);
print "Today is " . $shiredate->on_date . "\n";

print 

$days = 35;

until ($days == 35)
{
    $days++;
    
    my $shiredate = Date::Tolkien::Shire->new(time + ($days * 60 * 60 * 24));
    print "Today + $days is " . $shiredate->on_date . "\n";

}

*/
