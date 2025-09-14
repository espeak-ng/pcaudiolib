# Portable C Audio Library 1.3

- [Build Dependencies](#build-dependencies)
  - [Debian](#debian)
  - [Mac OS](#mac-os)
- [Building](#building)
- [Bugs](#bugs)
- [Example](#example)
- [License Information](#license-information)

----------

The Portable C Audio Library (pcaudiolib) provides a C API to different audio
devices. It supports:

| Audio Framework | Operating System |
|-----------------|------------------|
| ALSA            | Linux            |
| CoreAudio       | Mac OS           |
| OSS             | POSIX            |
| PulseAudio      | Linux            |
| QSA             | QNX              |
| XAudio2         | Windows          |

See the [ChangeLog](ChangeLog.md) for a description of the changes in the
various releases.

## Build Dependencies

In order to build the project, you need:

1.  an autotools system (`make`, `autoconf`, `automake`, `libtool`
    and `pkg-config`);
2.  a C compiler (e.g. gcc or clang).


Optionally, you need:

1.  the alsa development libraries to enable alsa audio output;
2.  the pulseaudio development library to enable pulseaudio output.

### Debian

Core dependencies:

| Dependency | Install                                                          |
|------------|------------------------------------------------------------------|
| autotools  | `sudo apt-get install make autoconf automake libtool pkg-config` |
| c compiler | `sudo apt-get install gcc`                                       |

Optional Libraries:

| Dependency     | Install                                    |
|----------------|--------------------------------------------|
| alsa           | `sudo apt-get install libasound2-dev`      |
| pulseaudio     | `sudo apt-get install libpulse-dev`        |

### Mac OS

To enable CoreAudio output support you need to have the coreaudio framework on
your system. Installing XCode along with the Mac OS SDK is the recommended way
of getting it. For Xcode on OS X 10.9 and earlier C11 compiler or newer is needed.

### Windows

Some of the Windows SDK APIs (e.g. the XAudio2 headers) don't compile
with a C compiler, so a C++ compiler is needed to compile them.

## Building

This project uses a standard autotools build system with an `autogen.sh` script.
You can thus build the project using:

	./autogen.sh
	./configure --prefix=/usr
	make

and install it using:

	sudo make install

## Bugs

Report bugs to the [pcaudiolib issues](https://github.com/espeak-ng/pcaudiolib/issues)
page on GitHub.

## Example
```C
#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include <pcaudiolib/audio.h>

#define AUDIO_RATE 22050
#define PI 3.14159265358979323846

void main() {
    //pcaudiolib uses return values to report errors
    int error = 0; // 0 means no error
    //create the audio device
    struct audio_object* my_audio
        = create_audio_device_object(NULL, "example program", "plays a sound");
    error = audio_object_open(my_audio, AUDIO_OBJECT_FORMAT_S16LE, AUDIO_RATE, 1);
    if (error != 0) {
        printf("failed to open device because %s",\
            audio_object_strerror(my_audio, error));
    }

    //synthasize a sound
    uint16_t sample_sound[AUDIO_RATE];
    for (size_t i = 0; i < AUDIO_RATE; i++) {
        //time in seconds
        double time = ((double) i) / (double) AUDIO_RATE;
        //sin(t) is 1 hz sine wave
        double t = time * (2*PI);
        //we play a 440hz A and the octave above
        double amplitude = sin(t * 440) + sin(t * 880);
        sample_sound[i] = (int16_t) (((double) INT16_MAX) / 2.0 * amplitude);
    }

    error = audio_object_write(my_audio, sample_sound, sizeof(sample_sound));
    if (error != 0) {
        printf("failed to write to device because %s",
            audio_object_strerror(my_audio, error));
    }

    //wait until the sound is done playing
    error = audio_object_drain(my_audio);
    if (error != 0) {
        printf("failed to drain to device because %s",
             audio_object_strerror(my_audio, error));
    }
    
    //now we clean up
    
    audio_object_close(my_audio); 
    // my_audio could now be openned to a different bitrate and format if we wanted 
   
    audio_object_destroy(my_audio); //frees my_audio 
}
```

## License Information

The Portable C Audio Library is released under the [GPL version 3](COPYING) or
later license.
