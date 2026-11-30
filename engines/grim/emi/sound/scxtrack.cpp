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

#include "common/mutex.h"
#include "common/textconsole.h"

#include "audio/mixer.h"
#include "audio/audiostream.h"

#include "engines/grim/debug.h"
#include "engines/grim/resource.h"
#include "engines/grim/emi/sound/codecs/scx.h"
#include "engines/grim/emi/sound/scxtrack.h"

namespace Grim {

SCXTrack::SCXTrack(Audio::Mixer::SoundType soundType) {
	_disposeAfterPlaying = DisposeAfterUse::NO;
	_soundType = soundType;
	_looping = false;
	_played = false;
	_loopsSeen = 0;
}

SCXTrack::~SCXTrack() {
	stop();
	if (_handle) {
		g_system->getMixer()->stopHandle(*_handle);
		delete _handle;
	}
}

bool SCXTrack::openSound(const Common::String &filename, const Common::String &soundName, const Audio::Timestamp *start) {
	Common::SeekableReadStream *file = g_resourceloader->openNewStreamFile(filename);
	if (!file) {
		Debug::debug(Debug::Sound, "Stream for %s not open", soundName.c_str());
		return false;
	}
	_soundName = soundName;
	SCXStream *scxStream = makeSCXStream(file, start, DisposeAfterUse::YES);
	if (!scxStream)
		return false;
	_stream = scxStream;
	applyLoopMode();
	_handle = new Audio::SoundHandle();
	return true;
}

bool SCXTrack::isPlaying() {
	if (!_handle)
		return false;

	return g_system->getMixer()->isSoundHandleActive(*_handle);
}

Audio::Timestamp SCXTrack::getPos() {
	if (!_stream)
		return Audio::Timestamp(0);
	return dynamic_cast<SCXStream *>(_stream)->getPos();
}

bool SCXTrack::play() {
	if (!_stream)
		return false;
	if (_played) {
		stop();
		dynamic_cast<SCXStream *>(_stream)->rewind();
	}
	_played = true;
	return SoundTrack::play();
}

void SCXTrack::setLooping(bool looping) {
	_looping = looping;
	applyLoopMode();
}

void SCXTrack::applyLoopMode() {
	if (!_stream)
		return;
	const bool music = _soundType == Audio::Mixer::kMusicSoundType;
	dynamic_cast<SCXStream *>(_stream)->setLoopMode(_looping || music, _looping);
}

bool SCXTrack::hasLooped() {
	if (!_stream)
		return false;
	const uint32 loops = dynamic_cast<SCXStream *>(_stream)->getLoopCount();
	const bool looped = loops != _loopsSeen;
	_loopsSeen = loops;
	return looped;
}

} // end of namespace Grim
