/* Audio API.
 *
 * Copyright (C) 2016 Reece H. Dunn
 * 
 * Documentation comments by Ribbon-otter in 2025
 *
 * This file is part of pcaudiolib.
 *
 * pcaudiolib is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * pcaudiolib is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with pcaudiolib.  If not, see <http://www.gnu.org/licenses/>.
 */



#ifndef PCAUDIOLIB_AUDIO_H
#define PCAUDIOLIB_AUDIO_H

#include <stdint.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C"
{
#endif

/** represent different binary formats for audio. 

Not all formats are supported on all platforms. 
AUDIO_OBJECT_FORMAT_S16LE appears widely supported though

*/
enum audio_object_format
{
	AUDIO_OBJECT_FORMAT_S8,
	AUDIO_OBJECT_FORMAT_U8,

	AUDIO_OBJECT_FORMAT_S16LE,
	AUDIO_OBJECT_FORMAT_S16BE,
	AUDIO_OBJECT_FORMAT_U16LE,
	AUDIO_OBJECT_FORMAT_U16BE,

	AUDIO_OBJECT_FORMAT_S18LE,
	AUDIO_OBJECT_FORMAT_S18BE,
	AUDIO_OBJECT_FORMAT_U18LE,
	AUDIO_OBJECT_FORMAT_U18BE,

	AUDIO_OBJECT_FORMAT_S20LE,
	AUDIO_OBJECT_FORMAT_S20BE,
	AUDIO_OBJECT_FORMAT_U20LE,
	AUDIO_OBJECT_FORMAT_U20BE,

	AUDIO_OBJECT_FORMAT_S24LE,
	AUDIO_OBJECT_FORMAT_S24BE,
	AUDIO_OBJECT_FORMAT_U24LE,
	AUDIO_OBJECT_FORMAT_U24BE,

	AUDIO_OBJECT_FORMAT_S24_32LE,
	AUDIO_OBJECT_FORMAT_S24_32BE,
	AUDIO_OBJECT_FORMAT_U24_32LE,
	AUDIO_OBJECT_FORMAT_U24_32BE,

	AUDIO_OBJECT_FORMAT_S32LE,
	AUDIO_OBJECT_FORMAT_S32BE,
	AUDIO_OBJECT_FORMAT_U32LE,
	AUDIO_OBJECT_FORMAT_U32BE,

	AUDIO_OBJECT_FORMAT_FLOAT32LE,
	AUDIO_OBJECT_FORMAT_FLOAT32BE,
	AUDIO_OBJECT_FORMAT_FLOAT64LE,
	AUDIO_OBJECT_FORMAT_FLOAT64BE,

	AUDIO_OBJECT_FORMAT_IEC958LE,
	AUDIO_OBJECT_FORMAT_IEC958BE,

	AUDIO_OBJECT_FORMAT_ALAW,
	AUDIO_OBJECT_FORMAT_ULAW,
	AUDIO_OBJECT_FORMAT_ADPCM,
	AUDIO_OBJECT_FORMAT_MPEG,
	AUDIO_OBJECT_FORMAT_GSM,
	AUDIO_OBJECT_FORMAT_AC3,
};

/** an opaque type that represents one audio device */
struct audio_object;

/**
Configure and ready an audio device for playback

@param object    A opaque pointer return by an earlier 
                 create_audio_device_object call
@param format    An value from the audio_object_format enum
                 As of 2025-09-13, espeak-ng uses
                 AUDIO_OBJECT_FORMAT_S16LE for everything.
@param rate      the audio sample rate in samples per sec
                 As of 2025-09-13, espeak-ng uses 22050
                 by default. 
@param channels  the number of audio channels.
                 As of 2025-09-13, espeak-ng use 1 for
                 everything

@return          returns non-zero on error
*/
int
audio_object_open(struct audio_object *object,
                  enum audio_object_format format,
                  uint32_t rate,
                  uint8_t channels);

/**
Inverse of audio_object_open; called before audio_object_destroy

@param object    A opaque pointer return by an earlier 
                 create_audio_device_object call
*/
void
audio_object_close(struct audio_object *object);

/**
Free resources associated with the audio object.
Inverse of create_audio_device_object

@param object    A opaque pointer return by an earlier 
                 create_audio_device_object call
*/
void
audio_object_destroy(struct audio_object *object);

/**
Send audio data to played on audio device

@param object    A opaque pointer return by an earlier 
                 create_audio_device_object call
                 audio_object_open should be called before
                 attempting to write
@param data      Pointer to the start of the binary data 
                 formatted as specified in audio_object_open
@param bytes     The length of the data to be passed in bytes

Once this function returns, it is safe to free data
or write other data to it.

@return          returns non-zero on error
*/
int
audio_object_write(struct audio_object *object,
                   const void *data,
                   size_t bytes);

/**
Block thread until the audio queued for the device has played.

Used, for example,  to prevent exiting the program
before audio playback is complete.

@param object    A opaque pointer return by an earlier 
                 create_audio_device_object call

@return          returns non-zero on error
*/
int
audio_object_drain(struct audio_object *object);

/**
Discard audio currently in queue to be played.

@param object    A opaque pointer return by an earlier 
                 create_audio_device_object call

@return          returns non-zero on error
*/
int
audio_object_flush(struct audio_object *object);

/**
Fetches textual descriptions of error codes

@param     object    A opaque pointer return by an earlier 
                     create_audio_device_object call
@param[in] error     the error code to be described 

@return              pointer to a c-string containing a human-readable
                     error code.

*/
const char *
audio_object_strerror(struct audio_object *object,
                      int error);

/**
Get an interface to the available audio system for playback

@param[in] device           the name of the audio device to use or
							NULL to use the default device  
@param[in] application_name human-readable name of your program to 
							pass to the audio system 
@param[in] description      human-readable description of your program
							to pass to the audio system 

@return    an opaque pointer which represents the audio device.
           You pass the pointer to the other audio library functions
*/
struct audio_object *
create_audio_device_object(const char *device,
                           const char *application_name,
                           const char *description);

#ifdef __cplusplus
}
#endif

#endif
