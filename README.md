# HUJI Coursework

Selected work from my Electrical Engineering and Computer Science degree at the Hebrew University of Jerusalem. The 11 projects below cover systems programming, software verification, computer vision and signal processing.

| Project | Tools | Focus | Files |
|---|---|---|---|
| [1. Stereo Mosaicing](#project-1) | Python, OpenCV | Stitch video frames into panoramas. | [Code](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/code) · [PDF](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/pdf/Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing.pdf) · [Results](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/results) |
| [2. Memory Latency](#project-2) | C++, Linux | Measure the cost of random memory access. | [Code](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency/code) · [Results](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency/results) |
| [3. User-Level Threads](#project-3) | C++, Linux | Schedule and switch between tasks. | [Code](Operating%20Systems%20-%20Ex%202%20-%20User-Level%20Threads/code) |
| [4. s-Java Verifier](#project-4) | Java | Catch errors before a program runs. | [Code](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code) · [PDF](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/pdf/Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier.pdf) |
| [5. Stable Diffusion](#project-5) | Python, PyTorch | Generate the same object in new scenes. | [Code](Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization/code) · [PDF](Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization/pdf/Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization.pdf) |
| [6. MapReduce](#project-6) | C++ | Split a job across several workers. | [Code](Operating%20Systems%20-%20Ex%203%20-%20MapReduce/code) |
| [7. Image Codec](#project-7) | MATLAB | Compare image quality and file size. | [Code](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code) · [PDF](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/pdf/Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec.pdf) |
| [8. Virtual Memory](#project-8) | C++ | Translate addresses and manage limited memory. | [Code](Operating%20Systems%20-%20Ex%204%20-%20Virtual%20Memory/code) |
| [9. Digital Communications](#project-9) | MATLAB | Recover messages from noisy signals. | [Code](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code) · [PDF](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/pdf/Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications.pdf) |
| [10. Markov Chain](#project-10) | C | Use one model for text and a board game. | [Code](C%20and%20C%2B%2B%20Programming%20-%20Ex%203b%20-%20Generic%20Markov%20Chain/code) |
| [11. Circuit Measurements](#project-11) | Oscilloscope | Compare circuit measurements with theory. | [PDF](Physics%20Lab%20-%20Lab%20-%20RC%2C%20RL%20and%20RLC%20Circuit%20Measurements/pdf/Physics%20Lab%20-%20Lab%20-%20RC%2C%20RL%20and%20RLC%20Circuit%20Measurements.pdf) |

[File-by-file guide and setup notes](FILES.md) · The examples below include individual and team projects.

<a name="project-1"></a>

## 1. Why does a straight path bend?

**[Stereo Mosaicing](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing)** · Image Processing · Ex 4 · Python, OpenCV

![Two video sequences stitched into panoramas. The grass on the right bends sharply upward.](docs/figures/alignment.png)

I matched corners across video frames, filtered out unreliable matches with RANSAC and joined narrow strips of each frame. In the second sequence, small errors in the estimated camera rotation built up across the video. The curve in the grass shows how a local mistake can change the shape of the whole scene.

[Source](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/code/ex4.py) · [Report](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/pdf/Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing.pdf) · [Aligned video](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/results/good_result.mp4) · [Drift video](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/results/bad_result.mp4) · [↑ Overview](#huji-coursework)

<a name="project-2"></a>

## 2. Same data, different speed

**[Memory Latency](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency)** · Operating Systems · Ex 1 · C++, Linux

![Random reads take longer as the data grows, while sequential reads stay near the bottom of the plot.](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency/results/results.png)

We timed two ways of reading an array: in order (orange) and at random (blue). Both were fast while the data fit in the processor’s smallest cache. As the array grew, the time for a random read rose sharply. The vertical lines mark the sizes of the processor’s different caches.

[Code](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency/code) · [Results](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency/results) · [↑ Overview](#huji-coursework)

<a name="project-3"></a>

## 3. Where does a paused task pick up?

**[User-Level Threads](Operating%20Systems%20-%20Ex%202%20-%20User-Level%20Threads)** · Operating Systems · Ex 2 · C++, Linux

![Example schedule: tasks A, B and C take turns on one processor, then each resumes in order.](docs/figures/threads.png)

I built a threading library that gives each task a turn on the processor. A timer interrupts the running task, and the library saves its place before starting the next one. In this example, A resumes after B and C. A sleeping or blocked task skips its turn until it is ready again.

[Code](Operating%20Systems%20-%20Ex%202%20-%20User-Level%20Threads/code) · [↑ Overview](#huji-coursework)

<a name="project-4"></a>

## 4. One missing value

**[s-Java Verifier](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier)** · Object-Oriented Programming · Ex 5 · Java

![Example: copying an uninitialized score is rejected. Giving score the value 12 first makes the assignment valid.](docs/figures/verifier.png)

Both examples declare a variable called `score`. Only the second gives it a value before copying it. We built a checker for a simplified version of Java that tracks where variables are visible, whether they have values and whether the types passed to a method match what it expects.

[Code](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code) · [Class diagram](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/pdf/Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier.pdf) · [↑ Overview](#huji-coursework)

<a name="project-5"></a>

## 5. When does more training stop helping?

**[Stable Diffusion](Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization)** · Image Processing · Ex 5 · Python, PyTorch

![A training image of a bottle followed by generated examples after 100, 500 and 1,000 training steps.](docs/figures/training.png)

I used DreamBooth and LoRA to adapt Stable Diffusion to a particular bottle. At 100 steps, the model produced a generic bottle. At 500, it captured the shape in a new setting. By 1,000, it was copying details like the sticker on the cap. The same prompt made the differences easier to see.

[Notebook](Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization/code/personalization.ipynb) · [PDF](Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization/pdf/Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization.pdf) · [↑ Overview](#huji-coursework)

<a name="project-6"></a>

## 6. Five words, two workers, one count

**[MapReduce](Operating%20Systems%20-%20Ex%203%20-%20MapReduce)** · Operating Systems · Ex 3 · C++

![Illustrative word count: split five words between workers, group identical words, then count three reds and two blues.](docs/figures/mapreduce.png)

Imagine two workers counting words in separate parts of a document. Both can find the same word. My MapReduce framework groups those matches before combining the counts. The key engineering problem was timing: workers have to finish sorting before the program can safely group their results.

[Code](Operating%20Systems%20-%20Ex%203%20-%20MapReduce/code) · [↑ Overview](#huji-coursework)

<a name="project-7"></a>

## 7. What disappears when a picture gets smaller?

**[Image Codec](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec)** · Advanced Signal Processing · Ex 4 · MATLAB

![Original and compressed images of a cat. Fine detail is lost around the paw and patterned background.](docs/figures/compression.png)

Look at the paw and the pattern in the upper left. We divided the image into 8 × 8 blocks and rounded the numbers describing the patterns in each block. This saved space at the cost of fine detail. We measured that tradeoff against JPEG, which preserved more detail at a similar size in our tests.

[Code](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code) · [PDF](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/pdf/Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec.pdf) · [↑ Overview](#huji-coursework)

<a name="project-8"></a>

## 8. Two neighbors stored far apart

**[Virtual Memory](Operating%20Systems%20-%20Ex%204%20-%20Virtual%20Memory)** · Operating Systems · Ex 4 · C++

![Example page table: consecutive pages 5 and 6 are stored in physical frames 2 and 9.](docs/figures/pages.png)

A program sees pages 5 and 6 side by side. In this example, the computer stores them in slots 2 and 9. We implemented the lookup that connects those two views. When memory fills up, the simulator looks for a reusable slot before choosing a page to move out.

[Code](Operating%20Systems%20-%20Ex%204%20-%20Virtual%20Memory/code) · [↑ Overview](#huji-coursework)

<a name="project-9"></a>

## 9. Can the receiver still find the message?

**[Digital Communications](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications)** · Advanced Signal Processing · Ex 3 · MATLAB

![Received signals at two noise levels. The start of the transmission is easy to see on the left and hidden by noise on the right.](docs/figures/noise.png)

On the left, you can see when the transmission starts. On the right, noise hides that boundary. We built a transmitter and receiver, added a known pattern to help the receiver find the start, and counted how many bits it read incorrectly as we changed the noise level.

[Code](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code) · [PDF](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/pdf/Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications.pdf) · [↑ Overview](#huji-coursework)

<a name="project-10"></a>

## 10. Why rolling a six can send you backward

**[Markov Chain](C%20and%20C%2B%2B%20Programming%20-%20Ex%203b%20-%20Generic%20Markov%20Chain)** · C and C++ Programming · Ex 3b · C

![Two possible moves from square 7. A roll of one leads to a ladder up to 30; a roll of six leads to a snake down to 4.](docs/figures/board.png)

From square 7, rolling a one takes the player to a ladder. Rolling a six lands on a snake. I built a C library that chooses the next step from the current state. The same library generates short messages by choosing the next word based on how often it followed the current word in sample text.

[Code](C%20and%20C%2B%2B%20Programming%20-%20Ex%203b%20-%20Generic%20Markov%20Chain/code) · [↑ Overview](#huji-coursework)

<a name="project-11"></a>

## 11. Finding the frequency with the strongest response

**[Circuit Measurements](Physics%20Lab%20-%20Lab%20-%20RC%2C%20RL%20and%20RLC%20Circuit%20Measurements)** · Physics Lab · Oscilloscope

![An oscilloscope trace of a charging capacitor and a plot comparing measured and predicted circuit response.](docs/figures/circuit.png)

We varied the input frequency and measured the voltage across a resistor. The circuit produced its strongest response at **24 kHz**, close to the **23.21 kHz** predicted from the component values. The peak on the right shows where the response was strongest.

[PDF](Physics%20Lab%20-%20Lab%20-%20RC%2C%20RL%20and%20RLC%20Circuit%20Measurements/pdf/Physics%20Lab%20-%20Lab%20-%20RC%2C%20RL%20and%20RLC%20Circuit%20Measurements.pdf) · [↑ Overview](#huji-coursework)
