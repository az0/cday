CREATE TABLE events (
eid SERIAL, 
event_type CHAR, 
month SMALLINT NOT NULL, 
day SMALLINT  NOT NULL, 
dow SMALLINT ,
e_month SMALLINT, -- NOT NULL for reminders
e_day SMALLINT, -- NOT NULL for reminders
year INT, -- NULL for reminders
country CHAR(3), -- ISO 3166
lang CHAR(3), -- RFC 3066 <http://www.ietf.org/rtf/rfc3066.txt>
message TEXT, 
UNIQUE (eid));
