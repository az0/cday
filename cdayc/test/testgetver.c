#include <stdio.h>
#include <stdlib.h>
//#include <netinet/tcp.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <errno.h>
#include <signal.h> /* for SIGPIPE */


#define DEBUG_GETLATESTVER		

void ignore_pipe(void)
/* Basically copied from Metcalfe's sockhelp.c, public domain */
{
  struct sigaction sig;

  sig.sa_handler = SIG_IGN;
  sig.sa_flags = 0;
  sigemptyset(&sig.sa_mask);
  sigaction(SIGPIPE,&sig,NULL);
}


/* Converts ascii text to in_addr struct.  NULL is returned if the address
   can not be found. */
/* Basically copied from Metcalfe's sockhelp.c, public domain */
struct in_addr *atoaddr(char * address)
{
  struct hostent *host;
  static struct in_addr saddr;

  /* First try it as aaa.bbb.ccc.ddd. */
  saddr.s_addr = inet_addr(address);
  if (saddr.s_addr != -1) {
    return &saddr;
  }
  host = gethostbyname(address);
  if (host != NULL) {
    return (struct in_addr *) *host->h_addr_list;
  }
  return NULL;
}


int socket_write(int sockfd, char *buffer, size_t count)
/*
 * Basically copied from sockhelp.c, originally by Vic Metcalfe 
 * (public domain).
 */
{
    size_t bytes_sent = 0;
    int this_write;
    
    while (bytes_sent < count)
    {
	do {
#ifdef DEBUG_GETLATESTVER		
	    printf("debug: writing %s (%i)to %i\n", buffer, count - bytes_sent, sockfd);
#endif	    
	    this_write = write(sockfd, buffer, count - bytes_sent);
	} while ((this_write < 0) && (errno == EINTR));
	if (errno != 0)
	{
	    fprintf(stderr, "error %i on socket write() = %s\n", errno, strerror(errno));
	}
#ifdef DEBUG_GETLATESTVER		    
	printf("debug: this_write = %i of %i, errno=%i\n", this_write, count, errno); 
#endif	
	if (this_write <= 0)
	{
	    return this_write;
	}
	bytes_sent += this_write;
	buffer += this_write;
    }
    return count;
}


int socket_puts(int sockfd, char *buffer)
{
    return (socket_write(sockfd, buffer, strlen(buffer)));
}

int sock_read(int sockfd, char *buf, size_t count)
/*
 * Basically copied from sockhelp.c, originally by Vic Metcalfe 
 * (public domain).
 */

{
    size_t bytes_read = 0;
    int this_read;
    
    
#ifdef DEBUG_GETLATESTVER		    
    printf("debug: sock_read(%i, x, x)\n", sockfd);
#endif
    while (bytes_read < count) {

    do
    {
	this_read = read(sockfd, buf, count - bytes_read);
	if (0 == this_read)
	{
	    usleep(20);
	}
    }
    while ( (this_read < 0) && (EINTR == errno) );
    if (this_read < 0)
      return this_read;
    else if (this_read == 0)
      return bytes_read;
    bytes_read += this_read;
    buf += this_read;
  }
  return count;
}
    
int sock_gets(int sockfd, char *str, size_t count)
/*
 * Basically copied from sockhelp.c, originally by Vic Metcalfe 
 * (public domain).
 */

{
  int bytes_read;
  int total_count = 0;
  char *current_position;
  char last_read = 0;

  current_position = str;
  while (last_read != 10) {
    bytes_read = read(sockfd, &last_read, 1);
    if (bytes_read <= 0) {
      /* The other side may have closed unexpectedly */
      return -1; /* Is this effective on other platforms than linux? */
    }
    if ( (total_count < count) && (last_read != 10) && (last_read !=13) ) {
      current_position[0] = last_read;
      current_position++;
      total_count++;
    }
  }
  if (count > 0)
    current_position[0] = 0;
  return total_count;
}


int get_latest_version(char **latest_version, char **error_message)
{
    int sock; /* specifies a socket */
    int conn; /* specifies a connection */
    char buffer[1024];
    int connected = 1;
    struct sockaddr_in address;
    struct in_addr *addr; /* stores Interent address */
    int this_write;
    int rc;
    int empties;
    
    ignore_pipe();
    
    strcpy(*latest_version, "unknown");
    strcpy(*error_message, "none");

#ifdef DEBUG_GETLATESTVER		    
     printf("debug: getting hostname\n"); 
#endif     
    //host = gethostbyname("cday.sourceforge.net");
    addr = atoaddr("127.0.0.1");

    if (NULL == addr)
    {
	strcpy(*error_message, "unknown network address");		
	return -1;
    }
    
    memset((char *) &address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(80);
    address.sin_addr.s_addr = addr->s_addr;

#ifdef DEBUG_GETLATESTVER		        
    printf("debug: socket() to %s on %d\n", inet_ntoa(*addr), htons(80));
#endif    
    sock = socket(AF_INET, SOCK_STREAM,0); 

    if (-1 == sock)
    {
	strcpy(*error_message, "socket() error");	
	return -1;	
    }

#ifdef DEBUG_GETLATESTVER		    
    printf("debug: connect()\n");    
#endif    
    conn = connect(sock, (struct sockaddr *) &address, sizeof(address));
    
    if (connected < 0)
    {
	strcpy(*error_message, "connect() error");	
	return -1;	    
    }
    
    socket_puts(sock, "GET /currentversion.xml HTTP/1.1\n");
    //socket_puts(sock, "Host: cday.sourceforge.net");    
    socket_puts(sock, "Host: localhost.localdomain\n");    
    socket_puts(sock, "User-Agent: cday\n");    
    socket_puts(sock, "Accept: text/html,text/html\n");        
    socket_puts(sock, "\n");            
    

#ifdef DEBUG_GETLATESTVER		        
    printf("debug: sock_read()\n");
#endif    
    empties =0;
    while (-1 != (rc = sock_read(sock, buffer, 1000)) && empties < 5)
    {
	if (0 == rc)
	{
	    empties++;
	    usleep(10);
	}
    
	if (rc > 0)
	{
	    printf("server (%i): \n--------------%s\n------------\n", rc, buffer);
	}
    }
    
    close(sock);
    
    return 1;

}


int main()
{
    char *pszLatestVersion;
    char *pszSocketError;    
    int rc;
    
    
    pszLatestVersion = malloc(30);
    pszSocketError = malloc(30);    
    rc = get_latest_version(&pszLatestVersion, &pszSocketError);
    
    printf("rc = %i\n", rc);
    printf("lv = %s\n", pszLatestVersion);
    printf("lv = %s\n", pszSocketError);    
    
    free(pszLatestVersion);
    free(pszSocketError);    
    
    
    
    return 0;
    
}


