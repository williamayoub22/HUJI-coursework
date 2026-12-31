# HUJI Coursework

Eleven projects from my B.Sc. in Electrical Engineering and Computer Science at the Hebrew University of Jerusalem, covering systems programming, software verification, computer vision and signal processing.

| Project | Tools | Focus | Files |
|---|---|---|---|
| [1. Stereo Video Mosaicing](#project-1) | Python, OpenCV | Stitch video frames into panoramas. | [Code](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/code) · [PDF](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/pdf/Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing.pdf) · [Results](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/results) |
| [2. Memory Latency](#project-2) | C++, Linux | Measure the cost of random memory access. | [Code](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency/code) · [Results](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency/results) |
| [3. User-Level Threads](#project-3) | C++, Linux | Schedule and switch between tasks. | [Code](Operating%20Systems%20-%20Ex%202%20-%20User-Level%20Threads/code) |
| [4. s-Java Verifier](#project-4) | Java | Check variable use, scope and method calls. | [Code](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code) · [PDF](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/pdf/Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier.pdf) |
| [5. Stable Diffusion](#project-5) | Python, PyTorch | Generate the same object in new scenes. | [Code](Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization/code) · [PDF](Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization/pdf/Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization.pdf) |
| [6. MapReduce](#project-6) | C++ | Run data processing tasks in parallel. | [Code](Operating%20Systems%20-%20Ex%203%20-%20MapReduce/code) |
| [7. Image Codec](#project-7) | MATLAB | Compare image quality and file size. | [Code](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code) · [PDF](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/pdf/Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec.pdf) |
| [8. Virtual Memory](#project-8) | C++ | Translate addresses and manage limited memory. | [Code](Operating%20Systems%20-%20Ex%204%20-%20Virtual%20Memory/code) |
| [9. Digital Communications](#project-9) | MATLAB | Recover messages from noisy signals. | [Code](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code) · [PDF](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/pdf/Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications.pdf) |
| [10. Markov Chain](#project-10) | C | Build a reusable probability model in C. | [Code](C%20and%20C%2B%2B%20Programming%20-%20Ex%203b%20-%20Generic%20Markov%20Chain/code) |
| [11. Circuit Measurements](#project-11) | Oscilloscope | Compare circuit measurements with theory. | [PDF](Physics%20Lab%20-%20Lab%20-%20RC%2C%20RL%20and%20RLC%20Circuit%20Measurements/pdf/Physics%20Lab%20-%20Lab%20-%20RC%2C%20RL%20and%20RLC%20Circuit%20Measurements.pdf) |

[File-by-file guide and setup notes](FILES.md)

<a name="project-1"></a>

## 1. Stereo Video Mosaicing

**Python, OpenCV, NumPy** · [Image Processing · Ex 4](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing) · Individual project

I built a pipeline that converts a camera sweep into a sequence of panoramic views. It detects corners in each frame, matches them across neighboring frames and uses RANSAC to reject matches that disagree with the estimated camera motion.

| Input video · 2× speed | Stitched output · original speed |
|:---:|:---:|
| ![Camera sweep across the lawn, path and trees](docs/figures/mosaic-input.gif) | ![Panorama combining the lawn, path and trees into a single wide view](docs/figures/mosaic-result.gif) |

The input contains **339 frames**. After alignment, the pipeline combines narrow vertical strips from those frames into **20 panoramic views**. Changing the strip position shifts the viewpoint across the output sequence.

[Source](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/code/ex4.py) · [Report](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/pdf/Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing.pdf) · [Full-resolution output](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/results/good_result.mp4) · [↑ Overview](#huji-coursework)

<a name="project-2"></a>

## 2. Memory Access Benchmark

**C++, Linux** · [Operating Systems · Ex 1](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency) · Team project

We measured how long it took to read arrays of increasing size in sequential and random order. Repeating each measurement let us compare average access times across the processor’s cache levels.

![Random reads take longer as the data grows, while sequential reads stay near the bottom of the plot.](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency/results/results.png)

The two access patterns took about the same time for small arrays. As the data grew beyond the fastest cache, random access time rose sharply while sequential reads remained relatively fast.

[Code](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency/code) · [Results](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency/results) · [↑ Overview](#huji-coursework)

<a name="project-3"></a>

## 3. User-Level Threading Library

**C++, Linux, POSIX signals** · [Operating Systems · Ex 2](Operating%20Systems%20-%20Ex%202%20-%20User-Level%20Threads) · Individual project

I implemented a preemptive scheduler that lets multiple tasks share one operating system thread. A virtual timer sets the length of each turn. When it expires, the scheduler saves the running task’s state with `sigsetjmp` and restores the next task’s state with `siglongjmp`.

The library supports creating, blocking, resuming, putting to sleep and terminating threads. It tracks sleep and blocking separately, so a thread whose sleep time has expired still waits if it remains blocked. The library temporarily masks the timer signal while changing the scheduling queues to prevent interruptions during an update.

[Code](Operating%20Systems%20-%20Ex%202%20-%20User-Level%20Threads/code) · [↑ Overview](#huji-coursework)

<a name="project-4"></a>

## 4. s-Java Static Verifier

**Java** · [Object-Oriented Programming · Ex 5](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier) · Team project

We developed a static checker for s-Java, a simplified Java language. It reads source files without executing them and detects errors such as using a variable before assigning it a value, changing a fixed value or passing the wrong type of argument to a method.

The checker reads each file twice. The first pass collects global variables. The second tracks local scopes, checks statements and records method calls. Once all method definitions are available, it checks each call against the expected inputs. This allows a method to be called before its definition appears in the file.

The checker reports three outcomes: `0` for valid code, `1` for invalid code and `2` for a file or input error.

[Code](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code) · [Class diagram](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/pdf/Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier.pdf) · [↑ Overview](#huji-coursework)

<a name="project-5"></a>

## 5. Stable Diffusion Personalization

**Python, PyTorch, DreamBooth, LoRA** · [Image Processing · Ex 5](Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization) · Individual project

I fine-tuned Stable Diffusion to generate a specific bottle in new settings. I compared different training sets and saved versions of the model at several points during training, using the same prompt to evaluate each one.

![A training image of a bottle followed by generated examples after 100, 500 and 1,000 training steps.](docs/figures/training.png)

At **500 training steps**, the model reproduced the bottle’s shape in a new setting. At 100 steps it produced a generic bottle, while at 1,000 it began copying details from the training images, including the sticker on the cap.

[Notebook](Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization/code/personalization.ipynb) · [PDF](Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization/pdf/Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization.pdf) · [↑ Overview](#huji-coursework)

<a name="project-6"></a>

## 6. Multithreaded MapReduce Framework

**C++, threads, mutexes, atomics** · [Operating Systems · Ex 3](Operating%20Systems%20-%20Ex%203%20-%20MapReduce) · Individual project

I built a framework that splits a data processing job across multiple worker threads. Each worker processes part of the input and sorts its own intermediate results. The framework then groups items with matching keys and distributes the groups to workers for the final calculation.

I used synchronization barriers to keep workers from advancing before the previous stage finished. Mutexes protect the shared work queue and output, while atomic counters let the caller track progress during each stage.

[Code](Operating%20Systems%20-%20Ex%203%20-%20MapReduce/code) · [↑ Overview](#huji-coursework)

<a name="project-7"></a>

## 7. Grayscale Image Compression

**MATLAB** · [Advanced Signal Processing · Ex 4](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec) · Team project

We built an image encoder and decoder that divide a grayscale image into 8 × 8 blocks. A discrete cosine transform separates broad changes in brightness from fine details. Rounding the resulting values reduces the amount of data needed to store each block.

![Original and compressed images of a cat. Fine detail is lost around the paw and patterned background.](docs/figures/compression.png)

We compared file size in bits per pixel with reconstruction quality measured by PSNR. JPEG preserved more detail at similar sizes in our tests. Within our implementation, storing brightness differences between neighboring blocks improved quality at a given size.

[Code](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code) · [PDF](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/pdf/Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec.pdf) · [↑ Overview](#huji-coursework)

<a name="project-8"></a>

## 8. Virtual Memory Manager

**C++** · [Operating Systems · Ex 4](Operating%20Systems%20-%20Ex%204%20-%20Virtual%20Memory) · Team project

We implemented address translation for a simulated memory system. A multilevel page table maps the addresses a program uses to the physical memory slots that hold its data. The manager creates missing tables as it walks through the address.

When a page needs space, the manager first looks for an empty table it can reuse, then for an unused slot. If both searches fail, it evicts the page farthest from the requested page in a circular ordering of page numbers. It updates the old mapping and restores the requested data before completing the read or write.

[Code](Operating%20Systems%20-%20Ex%204%20-%20Virtual%20Memory/code) · [↑ Overview](#huji-coursework)

<a name="project-9"></a>

## 9. Digital Communications System

**MATLAB** · [Advanced Signal Processing · Ex 3](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications) · Team project

We built a transmitter and receiver and tested how reliably they transferred a sequence of bits as noise increased. We compared pulse shapes and added a known sequence at the beginning of each message so the receiver could locate its starting point.

![Received signals at two noise levels. The start of the transmission is easy to see on the left and hidden by noise on the right.](docs/figures/noise.png)

The plots show the received signal under two noise conditions. We measured the fraction of incorrectly recovered bits at each noise level and compared the receiver’s performance with and without timing information.

[Code](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code) · [PDF](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/pdf/Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications.pdf) · [↑ Overview](#huji-coursework)

<a name="project-10"></a>

## 10. Generic Markov Chain Library

**C** · [C and C++ Programming · Ex 3b](C%20and%20C%2B%2B%20Programming%20-%20Ex%203b%20-%20Generic%20Markov%20Chain) · Individual project

I built a reusable library for choosing the next state in a sequence based on the current state. It stores the possible transitions and their frequencies. Each application supplies functions for copying, comparing, printing and freeing its own data.

I used the library in two programs. A text generator learns how often one word follows another in a sample document. A Snakes and Ladders simulator uses dice rolls and the board layout to define the possible moves. Both programs use the same transition logic without requiring the library to know how words or board positions are stored.

[Code](C%20and%20C%2B%2B%20Programming%20-%20Ex%203b%20-%20Generic%20Markov%20Chain/code) · [↑ Overview](#huji-coursework)

<a name="project-11"></a>

## 11. RC, RL and RLC Circuit Measurements

**Oscilloscope, frequency response analysis** · [Physics Lab](Physics%20Lab%20-%20Lab%20-%20RC%2C%20RL%20and%20RLC%20Circuit%20Measurements) · Team project

We measured how resistor, capacitor and inductor circuits respond to changes in voltage and frequency. We used oscilloscope traces to estimate charging and discharge times, then compared measured frequency responses with theoretical predictions.

![An oscilloscope trace of a charging capacitor and a plot comparing measured and predicted circuit response.](docs/figures/circuit.png)

The RLC circuit reached its highest measured output at **24 kHz**, compared with the predicted resonance frequency of **23.21 kHz**.

[PDF](Physics%20Lab%20-%20Lab%20-%20RC%2C%20RL%20and%20RLC%20Circuit%20Measurements/pdf/Physics%20Lab%20-%20Lab%20-%20RC%2C%20RL%20and%20RLC%20Circuit%20Measurements.pdf) · [↑ Overview](#huji-coursework)
