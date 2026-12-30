/**
 * The MIT License (MIT)
 *
 * Copyright (c) 2014-2022 Igor Zinken - https://www.igorski.nl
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
#include "wavegenerator.h"
#include "waveforms.h"
#include <algorithm>

using namespace Igorski::VST;

namespace Igorski {
namespace WaveGenerator
{
    // the only waveform in use is the square, which works as a gate: other waveforms remain silent

    WaveTable* generate( WaveForms waveformType )
    {
        WaveTable* waveTable = new WaveTable( TABLE_SIZE, 440.f );

        if ( waveformType != WaveForms::SQUARE ) {
            return waveTable;
        }

        float* outputBuffer = waveTable->getBuffer();

        if ( VST::SAMPLE_RATE <= ( WAVEFORM_CACHE_SAMPLE_RATE * 2 )) {
            std::copy( TABLE_SQUARE, TABLE_SQUARE + TABLE_SIZE, outputBuffer );
            return waveTable;
        }

        // positive in the first half, negative in the second, with gentle fades around the start/end of the waveform

        for ( int i = 0; i < TABLE_SIZE; ++i ) {
            float fade = std::min( 1.f, std::min( i, TABLE_SIZE - 1 - i ) * .25f );
            outputBuffer[ i ] = i < TABLE_SIZE / 2 ? fade : -fade;
        }
        return waveTable;
    }
}

} // E.O namespace Igorski
