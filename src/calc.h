/**
 * The MIT License (MIT)
 *
 * Copyright (c) 2020-2022 Igor Zinken - https://www.igorski.nl
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 * the Software, and to permit persons to whom the Software is furnished to do so,
 * subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
 * FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
 * COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
 * IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */
#ifndef __CALC_HEADER__
#define __CALC_HEADER__

#include <cmath>
#include <algorithm>
#include "global.h"

// internally we handle all audio as 32-bit floats (hence 0x7f800000)
// this methods is used by comb and allpass
#define undenormalise(sample) { if (((*(uint32 *)&(sample))&0x7f800000)==0) (sample) = 0.f; }

/**
 * convenience utilities to process values
 * common to the VST plugin context
 */
namespace Igorski {
namespace Calc {

    /**
     * convert given value in seconds to the appropriate
     * value in samples (for the current sampling rate)
     */
    inline int secondsToBuffer( float seconds )
    {
        return ( int )( seconds * Igorski::VST::SAMPLE_RATE );
    }

    /**
     * convert given value in milliseconds to the appropriate
     * value in samples (for the current sampling rate)
     */
    inline int millisecondsToBuffer( float milliseconds )
    {
        return secondsToBuffer( milliseconds / 1000.f );
    }

    // convenience method to ensure given value is within the 0.f - +1.f range

    inline float cap( float value )
    {
        return std::min( 1.f, std::max( 0.f, value ));
    }

    // convenience method to ensure a sample is in the valid -1.f - +1.f range

    inline float capSample( float value )
    {
        return std::min( 1.f, std::max( -1.f, value ));
    }

    // convenience method to round given number value to the nearest
    // multiple of valueToRoundTo
    // e.g. roundTo( 236.32, 10 ) == 240 and roundTo( 236.32, 5 ) == 235

    inline float roundTo( float value, float valueToRoundTo )
    {
        float resto = fmod( value, valueToRoundTo );

        if ( resto <= ( valueToRoundTo / 2 ))
            return value - resto;

        return value + valueToRoundTo - resto;
    }

    // inverts a 0 - 1 normalized min-to-max value to have 0 be the max and 1 the min

    inline float inverseNormalize( float value )
    {
        return ( 1.f - value ) / 1.f;
    }

    // convenience method to scale given value and its expected maxValue against
    // an arbitrary range (defined by maxCompareValue in relation to maxValue)

    inline float scale( float value, float maxValue, float maxCompareValue )
    {
        float ratio = maxCompareValue / maxValue;
        return ( float ) ( std::min( maxValue, value ) * ratio );
    }

    // cast a floating point value to a boolean true/false

    inline bool toBool( float value )
    {
        return value >= .5;
    }

    // converts the normalized 0 - 1 value for the gate
    // into musical subdivisions from 4 measures, 2 measures, 1 measure
    // and individual (num / measure) down to a 16th note in duration

    inline float gateSubdivision( float value )
    {
        int scaled = ( int ) round(( 18.f * value ) + 1.f );
        switch ( scaled ) {
            case 1:
                return 0.25f;
            case 2:
                return 0.5f;
            case 3:
                return 1;
            default:
                return -round( 1.f / 16.f - (( float ) scaled - 3.f ));
        }
    }

    // faster alternatives for sine, cosine and atan2 calculations
    // there will be some margins of error, but depending on use
    // case, these can be quite acceptable though be careful before
    // applying these anywhere in a DSP process

    inline float fastCos( float x )
    {
        // position within the cycle, -.5 to +.5, a quarter ahead as the parabolas below make a sine
        // (for negative values of x the cycle isn't corrected and the result can be far outside of -1 to +1. The
        // pitch shifter's sound depends on where it jumps, so the order of these operations matters)

        float turns    = x * ( 1.f / VST::TWO_PI );
        float position = turns - ( .25f + std::trunc( turns + .25f ));

        // two parabolas that meet at the zero crossings, bent towards the actual cosine

        float parabola = position * ( std::fabs( position ) * 16.f - 8.f );
        return parabola + .225f * parabola * ( std::fabs( parabola ) - 1.f );
    }

    inline float fastSin( float x )
    {
        return fastCos( x - VST::PI / 2.f );
    }

    inline float fastAtan2( float y, float x )
    {
        // starts at the diagonal of the quadrant x is in, and turns away from it by a polynomial
        // over the normalized difference of the two sides

        float width    = std::fabs( x );
        float height   = std::fabs( y ) + 1e-10f; // prevents dividing 0 by 0
        float ratio    = ( width - height ) / ( width + height );
        float turn     = ( .9817f - .1963f * ratio * ratio ) * ratio;
        float diagonal = M_PI / 2 - std::copysign( VST::PI / 4.f, x );
        float angle    = std::signbit( x ) ? diagonal + turn : diagonal - turn;

        return std::copysign( angle, y ); // also for a negative 0
    }
}
}

#endif
