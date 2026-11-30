/* ScummVM - Graphic Adventure Engine
 *
 * ScummVM is the legal property of its developers, whose names
 * are too numerous to list here. Please refer to the COPYRIGHT
 * file distributed with this source distribution.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 */

/**
 * @file
 * Sound decoder used in engines:
 * - sword1 (PSX port of the game)
 * - sword2 (PSX port of the game)
 * - tinsel (PSX port of the game)
 */

#ifndef AUDIO_DECODERS_XA_H
#define AUDIO_DECODERS_XA_H

#include "common/types.h"

#include "audio/audiostream.h"

namespace Common {
class SeekableReadStream;
}

namespace Audio {

class XAAudioStream : public RewindableAudioStream {
public:
	/**
	 * How the loop flags of the data are followed.
	 *
	 * @param followLoopPoints  jump back to the loop start after a loop end block (the default);
	 *                          otherwise the stream ends after that block
	 * @param repeat            start again at the beginning at the end of the data (off by default)
	 */
	virtual void setLoopMode(bool followLoopPoints, bool repeat) = 0;

	/** The number of times the stream jumped back, to a loop start or for a repeat. */
	virtual uint32 getLoopCount() const = 0;
};

/**
 * Takes an input stream containing XA ADPCM sound data and creates
 * an XAAudioStream from that.
 *
 * @param stream            the SeekableReadStream from which to read the XA ADPCM data
 * @param rate              the sampling rate
 * @param disposeAfterUse   whether to delete the stream after use.
 * @return   a new XAAudioStream, or NULL, if an error occurred
 */
XAAudioStream *makeXAStream(
	Common::SeekableReadStream *stream,
	int rate,
	DisposeAfterUse::Flag disposeAfterUse = DisposeAfterUse::YES);

} // End of namespace Audio

#endif
