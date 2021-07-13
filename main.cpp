/*
 *  SC18IS606 library
 *
 *  @author     Akifumi (Tedd) OKANO, NXP Semiconductors
 *  @version    0.1
 *  @date       13-July-2021
 *
 *  SC18IS606 is an "I2C-bus to SPI bridge"
 *  http://www.nxp.com/ (product infomation page will be updated later)
 */

#include "mbed.h"
#include "SC18IS606.h"

I2C         i2c( p28, p27 );
InterruptIn int_line( p21 );
SC18IS606   bridge( i2c );

#define WAIT_INTERVAL_mS    2

volatile int    int_flag    = false;

void int_handler()
{
    int_flag    = true;
}

int main()
{
    printf( "SC18IS606 Hello\r\n" );
    
    int_line.mode( PullUp );
    int_line.fall( &int_handler );
    i2c.frequency( 400 * 1000 );

    char    s[ 256 ];

    for ( int i = 0; i < 256; i++ ) {
        s[ i ]  = i;
    }

    while(1) {
        bridge.transfer( s, NULL, sizeof( s ) );

        while ( !int_flag )
            ;
            
        bridge.clear_interrupt();
        int_flag    = false;

        wait_ms( WAIT_INTERVAL_mS );
    }
}
