# FINDINGS ONLY — no recommendations

**Date:** 2026-12-03 (America/Los_Angeles)  
**Subject:** Programming languages, frameworks, and tools Ableton engineers have publicly said they use to build Live, Push, Note, Move, Link, Max for Live integration, and related products.  
**Scope:** Official Ableton pages, staff interviews and conference talks, public GitHub repositories under [github.com/Ableton](https://github.com/Ableton), and dated job or talk descriptions. Lookup only. This file contains no product advice.

Sources were opened this turn. Every claim is tied to a URL. Where something is undated, unofficial, or no longer confirmed, that is stated. A third-party page is used only when it quotes or reproduces a public statement, or when an official page is gone.

This is a companion to `research-ableton-ai.md`, which covers machine-learning features, not the general toolchain.

---

## 1. Short answer

Ableton Live is, in public staff accounts, a long-lived **C++** desktop application. It runs on **Windows**, **macOS**, and, in Push 3 Standalone, on an **embedded Linux** computer that runs Live. The shipping Live UI is described in January 2025 as a **homegrown view / UI framework**, not a stock toolkit, with **Metal** GPU rendering on Mac and a Windows GPU path then still in progress. Hardware control, Push-related UI code, and a documented API shared with Max for Live sit largely in **Python**. Note is an **iOS** app; Move is a separate hardware product. Both share some device DSP with Live, but their audio engine was described as a new engine written from scratch.

Public open-source work under the Ableton GitHub org includes **Ableton Link** (header-only C++, CMake, Catch tests), Qt/QML styling libraries, Jenkins shared libraries, and Max-for-Live tooling. An official 2016 talk said Live was built with a Python “build-system” on top of **GYP**, and that Push 2’s color display rendered a **Qt Quick** scene. I found no later official page confirming that those build or Push-display choices are still in force in 2026.

---

## 2. Live: languages, platforms, and UI (January 2025)

Tobi Hahn, then described as tech principal for Live and an engineering manager, spoke on Software Engineering Daily on January 22, 2025.

On the core stack:

> “Live is mostly a C++ application and it is also cross-platform. Cross-platform originally means that we support Windows and macOS, but since the release of Push Standalone, which also runs live on an embedded Linux computer. So, we fundamentally have three platforms on which Live has to run.”

He said the codebase goes back to the start of the company (about 25 years at the time of the interview), with a lot of homegrown types that today would often come from the standard library: custom pointer and string classes, legacy **UTF-16** strings, and newer **UTF-8** parts.

On the UI, the published transcript writes “Vue framework.” In context he is describing a **homegrown UI / view framework** from the early 2000s, not the JavaScript library Vue.js. He later calls it “our own UI framework” and a “widget zoo with deep inheritance.” He said they tried “porting to a new UI framework” and “had to learn the hard way that a big rewrite isn’t a good idea.” They then added GPU rendering:

> “We first had a project to accelerate Mac rendering using Apple’s metal technology. And we’re now in the process of doing the same on the Windows side.”

They still target about a 60 Hz UI frame rate, which CPU rendering could not hold on 4K/5K displays.

On the browser (the in-app library, not a web browser), he said it is “backed by a large database on the same computer” and, when asked if it was SQLite: “I think it is a SQLite database under the hood, yes.”

Sources: [Software Engineering Daily episode page](https://softwareengineeringdaily.com/podcasts/ableton-live-with-tobias-hahn/); [published transcript](https://softwareengineeringdaily.com/wp-content/uploads/2025/01/SED1796-Ableton.txt).

**Not found in that interview or in official Live docs opened this turn:** the C++ standard version used in Live (C++11/17/20), the exact compilers and versions (MSVC, Xcode, Clang, GCC) used to ship Live, or a named third-party UI toolkit (Qt, JUCE, etc.) as the current Live GUI.

---

## 3. Python, hardware, Push, Max for Live, Note, and Move

In the same January 2025 interview, Hahn described a **remote script framework** for hardware, used for the first Push. Push 2 added a full-color display; he said the rendering technology they had tried for Live “wasn’t good enough for Live, but for Push, it just did the job.” Live and Push share a lot of code. On Push 3:

> “Especially with Push 3, we have tethered and standalone. In standalone, it is a Linux computer running Live. There’s obviously an additional part of the software that does all the Push UX rendering the display, but for standalone also doing mundane stuff like connecting to Wi-Fi… That code is very close to the live code. A lot of it lives in Python. We have a Python API into Live, which is mostly the same API that we also expose via Max for Live and these two evolve in lockstep.”

He said newer products **Note** and **Move** are more loosely coupled, but share modules “especially around all the sound generation and effects” so a jam started on Move or Note can continue in Live with the same sound. Then:

> “The audio engine, for example, on Note and Move is a new audio engine that we rewrote from scratch with the idea that maybe it could replace the Live engine one day. But I think we discovered there is a lot of knowledge and special cases and functionality in the Live engine that would just take a lot of time to add to the new engine.”

Source: [SED transcript](https://softwareengineeringdaily.com/wp-content/uploads/2025/01/SED1796-Ableton.txt).

**MIDI Remote Scripts.** Ableton’s official help page states that remote scripts (control surfaces) ship with Live for supported controllers, that **Live 10 and earlier used Python 2**, and that this **“has been upgraded to Python 3, as of Live 11.”** Custom and third-party scripts must use Python 3 in Live 11 and later. As of Live 10.1.13, scripts can live in a “Remote Scripts” folder in the User Library.

Source: [Ableton Help, “Installing third-party remote scripts”](https://help.ableton.com/hc/en-us/articles/209072009-Installing-third-party-remote-scripts).

I did **not** find an official Ableton page, opened this turn, that names the exact Python 3.x version bundled with Live 12.

**Max for Live.** Official Ableton help says everything in Live’s API that Max for Live can see is in the **Live Object Model (LOM)**. Access is through Max objects (`live.object`, `live.observer`, `live.path`) or through the **Max `js` object** and the **LiveAPI JavaScript** interface. Detailed LOM reference is published by Cycling ’74.

Sources: [Ableton Help, “Controlling Live using Max for Live”](https://help.ableton.com/hc/en-us/articles/5402681764242-Controlling-Live-using-Max-for-Live); [Cycling ’74, Live Object Model](https://docs.cycling74.com/apiref/lom/).

Ableton’s public [m4l-connection-kit](https://github.com/Ableton/m4l-connection-kit) repo describes Connection Kit devices as written in **Max**, with some devices using Max’s `js` object (JavaScript) and example C++ and Processing code. [maxdevtools](https://github.com/Ableton/maxdevtools) is Ableton’s published toolkit for building Max devices (guidelines, patch-code standard, `maxdiff`, JavaScript/Python/Max). The patch-code standard mentions JavaScript in Max (`"use strict"`, two-space indent) and cites the C++ Core Guidelines as inspiration; it does not claim Live itself is written in Max.

At ADC 2023, Alex Korach was listed as a software engineer “in the Max for Live team at Ableton, helping take care of the integration between Max/MSP and Live.” Source: [ADC 2023 schedule / speaker listing](https://adc23.sched.com/list/descriptions/). That listing confirms a dedicated integration team; I did not treat talks on that page as Ableton-toolchain talks unless the speaker said the work was Ableton’s.

---

## 4. UI toolkits: homegrown Live UI, Qt on Push (2016), and an undated job mention

**Live (2025):** Hahn’s account is a custom UI framework plus Metal on Mac and a Windows GPU port in progress. See section 2.

**Push 2 display (2016):** Alain Martin’s EuroPython 2016 talk abstract, hosted on the official conference site and mirrored in his repo, states:

> “Live is a C++ desktop application built from a 15-year old code base. Push is an instrument embedding a multicolor display which renders a Qt Quick scene powered by Qt.”

He also said Link was offered to app developers as **LinkKit**, an iOS SDK, and that Ableton developers used Python to build and test C, C++, and Objective-C, with an internal “build-system” of Python scripts (`configure.py`, `build.py`, `run.py`) **based on GYP**.

Sources: [EuroPython 2016 talk page](https://ep2016.europython.eu/conference/talks/python-as-the-keystone-of-building-and-testing-c-applications.html); [ala-ableton/using-python-to-build-cpp-apps](https://github.com/ala-ableton/using-python-to-build-cpp-apps) (includes a [YouTube recording](https://youtu.be/zZPGRV5Kw70)).

This is a **2016** staff talk. I found no later official page confirming that Push 3’s display is still Qt Quick, or that Live’s ship build is still GYP-based, in 2026.

**aqt-stylesheets:** Ableton’s public repo [Ableton/aqt-stylesheets](https://github.com/Ableton/aqt-stylesheets) is “a library for Qt/QML that allows you to apply CSS stylesheets to QML applications,” depending on Qt (>= 5.3), Boost, and CMake. That shows Ableton published Qt/QML tooling. It does not, by itself, prove that the current Live application window is a Qt app.

**Job posting mentioning Qt/QML for Live:** A third-party board, [EDMJobs, “Application Development Engineer”](https://edmjobs.com/job/ableton-berlin-germany-2-application-development-engineer/), reproduced text that describes Focus Area Sound (modern C++ for the audio engine, Max for Live, and “over 60 real-time audio effects and instruments”), Focus Area Live (domain models and GUI, “using exciting technologies such as Qt/QML, and staying current with the latest advances in C++”), and Focus Area Hardware (a “custom Python framework” for hardware integration, plus contributions to Live’s C++). The official jobs page on 2026-12-03 listed only a legal traineeship ([ableton.com/en/jobs](https://www.ableton.com/en/jobs/)). The EDMJobs URL returned HTTP 500 when fetched this turn; I did not recover a date or an official ableton.com copy of that posting. Treat the Qt/QML line as an undated, third-party reproduction, not as confirmation of the 2025 shipping UI.

---

## 5. Build system, CI, and tests

**2016 build-system (Python + GYP).** See section 4. No public confirmation after 2016 that Live still uses GYP.

**Tests and CI (Hahn, January 2025).** After a “quality crisis” about 15 years earlier, they introduced **unit tests on a homegrown test framework**, then an **acceptance-test** layer using **Cucumber** (Ruby) talking into the native app. Cucumber rewrites forced them onto an old Ruby, so they rewrote a compatible runner in Python and named it **Cornichons** (“little cucumbers”). “Now our acceptance test suite runs on our own Python-based Cornichons.”

CI is in-house: servers and a team that provides VMs. Engineers can trigger runs on pull requests. They have **“old CI”** (a very old Jenkins) and **“new CI”** (a more recent stack); porting between them is “a very big project.” Code merged to main must be **paired or reviewed by at least one other engineer**. Some areas (for example changing audio drivers) are still hard to unit-test.

Source: [SED transcript](https://softwareengineeringdaily.com/wp-content/uploads/2025/01/SED1796-Ableton.txt).

**Jenkins case study (Nik Reiman, Ableton Developer Tools).** An official-feeling Continuous Delivery Foundation case study, written while Live was at version 10, says Live “contains millions of lines of C++ code,” that every commit had to be fully tested, and that Ableton used Jenkins (migrating toward Jenkins 2 / Groovy pipelines). They considered Travis and AppVeyor; Mac GUI tests with **Cucumber** needed a graphical login, which hosted CI did not handle well. The old Jenkins instance had **over 70 build nodes**. They wrote custom middleware between GitHub and Jenkins because some builds were too long to trigger on every push. Acceptance tests “take several hours to run because each test must launch Live, simulate user actions, and then check whether everything went as expected.” The article is about the Live 10 era and does not give a publication date on the page opened this turn.

Source: [CD Foundation, “Jenkins Case Study: Ableton”](https://cd.foundation/case-studies/jenkins-case-studies/jenkins-case-study-ableton/), by Nik Reiman.

**Public Jenkins tooling.** Ableton publishes Jenkins shared libraries, including [Ableton/python-pipeline-utils](https://github.com/Ableton/python-pipeline-utils) (Groovy helpers for pyenv, virtualenv, and pytest) and [Ableton/postgres-pipeline-utils](https://github.com/Ableton/postgres-pipeline-utils), plus [Ableton/ansible-role-jenkins-jcasc](https://github.com/Ableton/ansible-role-jenkins-jcasc) (Ansible + Jenkins Configuration as Code). These show how Ableton documents CI for some public or internal Python/Jenkins projects. They do not, by themselves, describe Live’s private “old CI / new CI” in 2025.

---

## 6. Public GitHub (github.com/Ableton)

The org page, opened 2026-12-03, says Ableton has **29 public repositories**: [github.com/Ableton](https://github.com/Ableton). The anonymous GitHub API was rate-limited this turn, so this is not a complete inventory of all 29. Repos confirmed by opening them or their READMEs:

| Repo | What the repo itself says | Languages / tools named |
| --- | --- | --- |
| [Ableton/link](https://github.com/Ableton/link) | Ableton Link: sync beat, tempo, phase (and optionally start/stop and arrangement position). Header-only C++ library, dual GPLv2+ / proprietary. | C, C++, CMake, Python; unit tests use [Catch](https://github.com/Ableton/link); examples use CMake. Build requirements listed in the README: Windows MSVC 17 2022 (ASIO SDK optional for examples), Mac Xcode 16.2.0, Linux Clang 13 or GCC 10; “C++17 support.” iOS apps are directed to LinkKit, not this repo. |
| [Ableton/linkkit](https://github.com/Ableton/linkkit) | iOS SDK for Link (C / Objective-C interface, per [ableton.github.io](https://ableton.github.io/)). | iOS SDK; licensing is separate from the open-source C++ library. |
| [Ableton/push-interface](https://github.com/Ableton/push-interface) | Push 2 MIDI and display interface manual. Points to the JUCE example repo below. | Documentation. |
| [Ableton/push2-display-with-juce](https://github.com/Ableton/push2-display-with-juce) | **Archived** example: C++ demo of talking to the Push 2 display using **JUCE** (`juce::Graphics`), libusb, Xcode / VS 2013 / Linux Makefile. README says the low-level USB display classes are **not** tied to JUCE and can be used in another framework. This is a third-party-developer example, not a statement that Live is built with JUCE. | C++, JUCE, libusb |
| [Ableton/atria](https://github.com/Ableton/atria) | “A toolkit for modern C++ development” (C++11, Boost, googletest). README now says the repo is **unmaintained**. Related talk: Juan Pedro Bolívar Puente (then an Ableton engineer), CppCon 2015, “Transducers, from Clojure to C++.” | C++11, Boost, googletest, CMake/Doxygen |
| [Ableton/aqt-stylesheets](https://github.com/Ableton/aqt-stylesheets) | CSS stylesheets for Qt/QML applications. | Qt >= 5.3, Boost, CMake, ctest |
| [Ableton/m4l-connection-kit](https://github.com/Ableton/m4l-connection-kit) | Max for Live Connection Kit. | Max, some JavaScript (`js` object), C++, Processing |
| [Ableton/maxdevtools](https://github.com/Ableton/maxdevtools) | Tools Ableton uses when building Max devices. | Max, JavaScript, Python, Alloy (for maxdiff) |
| [Ableton/python-pipeline-utils](https://github.com/Ableton/python-pipeline-utils) | Jenkins shared library for Python. | Groovy, pyenv, virtualenv, pytest, Gradle for the library’s own tests |
| [Ableton/postgres-pipeline-utils](https://github.com/Ableton/postgres-pipeline-utils) | Jenkins shared library (Postgres-related). | Jenkins / Groovy (page opened; not fully inventoried) |
| [Ableton/ansible-role-jenkins-jcasc](https://github.com/Ableton/ansible-role-jenkins-jcasc) | Ansible role to provision Jenkins with Configuration as Code. | Ansible, YAML, Jenkins |

[ableton.github.io](https://ableton.github.io/) also describes **LinkKit** (iOS, C / Objective-C) and **ALSExportKit / Live Set Export** for iOS (restricted license; not a public source dump of Live).

**Extensions SDK.** Official docs say the SDK is “an open JavaScript toolkit” / “modern JavaScript and TypeScript,” running on **Node.js**, with **Node JS v24.16.0 (LTS)** required to develop, in Live 12 Suite beta 12.4.5+. Sources: [Ableton blog, June 2, 2026](https://www.ableton.com/en/blog/introducing-extensions-sdk/); [Extensions FAQ](https://help.ableton.com/hc/en-us/articles/27303428331420-Ableton-Extensions-FAQ); [ableton.github.io/extensions-sdk](https://ableton.github.io/extensions-sdk/); [product page](https://www.ableton.com/en/live/extensions/). `https://github.com/Ableton/extensions-sdk` returned **404** this turn, so the public GitHub repo path was not confirmed under that name.

---

## 7. Conference talks and other staff comments

- **Tobi Hahn**, Software Engineering Daily, January 22, 2025 — Live C++, three platforms, custom UI, Metal, Python API, Cornichons, Jenkins old/new CI. Sources in section 2.
- **Alain Martin**, EuroPython 2016 — Python + GYP “build-system”; Push display as Qt Quick. Sources in section 4.
- **Juan Pedro Bolívar Puente**, then an Ableton software engineer, [CppCon 2015 speaker bio](https://cppcon2015.sched.com/speaker/juanpe.bolivar): work on Push and Live, coordinates an “Open Source Guild,” “most experienced in C++ and Python,” talk “[Transducers: generalized, composable and functional transformations](https://www.youtube.com/watch?v=vohGJjGxtJQ).” The talk is about a C++ transducers library (see atria), not a full Live architecture dump.
- **Rachel Susser**, software engineer on **Live’s audio engine**, [ADC 2025](https://conference.audio.dev/session/2025/efficient-task-scheduling-in-a-multithreaded-audio-engine/) (November 11, 2025, Bristol): “Efficient Task Scheduling in a Multithreaded Audio Engine,” including work-stealing queues for scheduling audio tasks in a DAW. Her bio says she develops real-time audio software in **C++** and founded a Better Code Study Group at Ableton.
- **Alex Korach**, ADC 2023 speaker listing: Max for Live integration team (see section 3).
- **Oliver Larkin**, ADC 2023 bio: “I’m a software engineer at Ableton, but at ADC23 I am presenting one of my many personal audio programming projects” (iPlug2). That talk is personal, not an Ableton toolchain source. Source: [ADC 2023 schedule](https://adc23.sched.com/list/descriptions/).

I did not find a 2023–2026 Meeting C++ or CppCon talk, opened this turn, in which an Ableton engineer walked through Live’s current compiler or build-system versions.

---

## 8. Note (iOS) and Move

Hahn (January 2025) said Note is an iOS app, Move is a “small [groove] box,” they share DSP with Live, and they use a newer audio engine. He did not name Swift, Objective-C, or a UI framework for either product.

A July 2018 discussion on the Loopy Pro forum quotes an Ableton iOS engineer posting: “We have the majority of our code in Swift, but also like to work in C++, Objective-C, and C, when appropriate,” for a team on “Ableton’s next generation of products.” Source: [Loopy Pro Forum, July 2018](https://forum.loopypro.com/discussion/26828/ableton-hiring-ios-developer/p2). I did not open the original official job page. Note launched later; this quote should not be treated as a confirmed 2026 stack for Note or Move without an official Ableton page.

---

## 9. Machine-learning tooling (pointer only)

Product ML features and the January 2026 Senior Machine Learning Research Engineer post (deep learning, PyTorch, ML Ops) are documented in `research-ableton-ai.md`. That posting is no longer on [ableton.com/en/jobs](https://www.ableton.com/en/jobs/) as of 2026-12-03.

---

## 10. What was not found

- No official 2026 description of Live’s build system (whether it is still Python + GYP, or has moved to CMake, Ninja, or something else).
- No official list of compiler versions used to ship Live, Push 3 Standalone, Note, or Move.
- No official statement that Live’s application UI is currently Qt, QML, JUCE, or Vue.js. The 2025 interview describes a custom framework; Qt Quick is documented for the Push 2 display in 2016; JUCE appears only in an archived Push 2 display *example*.
- No official, dated confirmation of Swift as Note’s current language (only a 2018 job quote on a third-party forum).
- No official page naming the exact Python 3.x used for Live 12 remote scripts.
- No public `github.com/Ableton/extensions-sdk` repository (404 this turn), though official docs exist.
- The official jobs page on 2026-12-03 had no engineering roles to inspect.
- A complete list of all 29 public Ableton repos was not retrieved (GitHub API rate limit); section 6 lists those confirmed by opening them.
