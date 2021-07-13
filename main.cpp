#include "mbed.h"
#include "SC18IS606.h"

I2C         i2c( p28, p27 );
InterruptIn int_line( p21 );
SC18IS606   bridge( i2c );

volatile int    int_flag    = false;

void int_handler()
{
    int_flag    = true;
}

int main()
{
    int_line.mode( PullUp );
    int_line.fall( &int_handler );
    i2c.frequency( 400 * 1000 );

    s[ 256 ]

    for ( int i = 0; i < 256; i++ ) {
        s[ i ]  = i;
    }

    while(1) {
        bridge.transfer( s, NULL, sizeof( s ) );

        while ( !int_flag )
            ;
            
//        i2c.write( TARG_ADDRESS, &int_clear, sizeof( int_clear ) );
        char    dummy;
        bridge.config( Clear_Interrupt, dummy );
        int_flag    = false;

        wait_ms( 2 );
    }
}
