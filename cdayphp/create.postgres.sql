CREATE TABLE events (
eid SERIAL, 
type CHAR, 
month SMALLINT NOT NULL, 
day SMALLINT  NOT NULL, 
dow SMALLINT , -- 1= Mon, 2=Tue, 3=Wed, 4=Thu, 5=Fri, 6 = Sat, 7=Sun
e_month SMALLINT, -- NOT NULL for reminders
e_day SMALLINT, -- NOT NULL for reminders
year INT, -- NULL for reminders
country CHAR(3), -- ISO 3166
moveable_feast CHAR(9), -- Easter, Ash Wednesday, et. al.
lang CHAR(3), -- RFC 3066 <http://www.ietf.org/rtf/rfc3066.txt>
message TEXT, 
UNIQUE (eid));
