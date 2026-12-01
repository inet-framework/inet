The builds and the scheduled tests: the last completed run of each workflow. The tests of each change: the run of the merge queue that landed the master head.

[![Build: Linux](https://github.com/inet-framework/inet/actions/workflows/build-linux.yml/badge.svg)](https://github.com/inet-framework/inet/actions/workflows/build-linux.yml)
[![Build: Mac OS](https://github.com/inet-framework/inet/actions/workflows/build-macos.yml/badge.svg)](https://github.com/inet-framework/inet/actions/workflows/build-macos.yml)
[![Build: Windows](https://github.com/inet-framework/inet/actions/workflows/build-windows.yml/badge.svg)](https://github.com/inet-framework/inet/actions/workflows/build-windows.yml)

[![Test: chart](https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=Chart%20tests&label=Test%3A%20chart&logo=github)](https://github.com/inet-framework/inet/actions/workflows/chart-tests.yml?query=event%3Amerge_group)
[![Test: coverage](https://github.com/inet-framework/inet/actions/workflows/coverage-tests.yml/badge.svg)](https://github.com/inet-framework/inet/actions/workflows/coverage-tests.yml)
[![Test: feature](https://github.com/inet-framework/inet/actions/workflows/feature-tests.yml/badge.svg)](https://github.com/inet-framework/inet/actions/workflows/feature-tests.yml)
[![Test: fingerprint](https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=Fingerprint%20tests&label=Test%3A%20fingerprint&logo=github)](https://github.com/inet-framework/inet/actions/workflows/fingerprint-tests.yml?query=event%3Amerge_group)
[![Test: module](https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=Module%20tests&label=Test%3A%20module&logo=github)](https://github.com/inet-framework/inet/actions/workflows/module-tests.yml?query=event%3Amerge_group)
[![Test: packet](https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=Packet%20tests&label=Test%3A%20packet&logo=github)](https://github.com/inet-framework/inet/actions/workflows/packet-tests.yml?query=event%3Amerge_group)
[![Test: protocol](https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=Protocol%20tests&label=Test%3A%20protocol&logo=github)](https://github.com/inet-framework/inet/actions/workflows/protocol-tests.yml?query=event%3Amerge_group)
[![Test: queueing](https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=Queueing%20tests&label=Test%3A%20queueing&logo=github)](https://github.com/inet-framework/inet/actions/workflows/queueing-tests.yml?query=event%3Amerge_group)
[![Test: speed](https://img.shields.io/badge/Test%3A%20speed-disabled-lightgrey?logo=github)](https://github.com/inet-framework/inet/blob/master/.github/workflows/speed-tests.yml.disabled)
[![Test: statistical](https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=Statistical%20tests&label=Test%3A%20statistical&logo=github)](https://github.com/inet-framework/inet/actions/workflows/statistical-tests.yml?query=event%3Amerge_group)
[![Test: unit](https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=Unit%20tests&label=Test%3A%20unit&logo=github)](https://github.com/inet-framework/inet/actions/workflows/unit-tests.yml?query=event%3Amerge_group)
[![Test: validation](https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=Validation%20tests&label=Test%3A%20validation&logo=github)](https://github.com/inet-framework/inet/actions/workflows/validation-tests.yml?query=event%3Amerge_group)

<!-- No test runs after a push to master: the merge queue lands only a group whose full run passed, and it pushes the commit of the group (TR-CI-FULL-RUN). So a test badge above shows the aggregate check of its workflow on the master head, which is the check of the group that landed the head; after a landing outside the queue, it shows "no check runs" until the next landing. A build badge and the badges of the scheduled tests show the result of the last completed run of their workflow. The collapsed table shows the state of each job on the current master head: queued, pending, passing or failing. All small badges are blue, because shields.io can change the color only for all states together, and its default grey for queued and pending looks inactive. The label of a small badge is the matrix part of the job name. A small badge finds its job by the exact name, so a change of a job name or of a matrix needs the same change here: a group runs the unit, module, queueing, protocol and packet tests in coverage mode, and the statistical and chart tests in 3 splits. The fingerprint badge shows the aggregate job `Fingerprint tests`, because the splits of its matrix change from run to run. The three build workflows all have the jobs main (debug) and main (release), so on a head with a weekly build, the small build badges also show the macOS and Windows jobs; a push to master that changes src also builds main (coverage). The weekly workflows do not run on each head, so they have no row. The speed test needs CPU performance counters, which GitHub runners do not have. -->

<details>
<summary>State of each job on the master head</summary>

| Workflow | Jobs |
| --- | --- |
| [Build: Linux][build-linux-runs] | [![Build: Linux: job main (debug) on the master head][build-linux-head-debug]][build-linux-runs][![Build: Linux: job main (release) on the master head][build-linux-head-release]][build-linux-runs][![Build: Linux: job main (coverage) on the master head][build-linux-head-coverage]][build-linux-runs] |
| [Test: chart][chart-tests-runs] | [![Test: chart: job chart-tests (release, 0) on the master head][chart-tests-head-release-0]][chart-tests-runs][![Test: chart: job chart-tests (release, 1) on the master head][chart-tests-head-release-1]][chart-tests-runs][![Test: chart: job chart-tests (release, 2) on the master head][chart-tests-head-release-2]][chart-tests-runs] |
| [Test: fingerprint][fingerprint-tests-runs] | [![Test: fingerprint: job Fingerprint tests on the master head][fingerprint-tests-head]][fingerprint-tests-runs] |
| [Test: module][module-tests-runs] | [![Test: module: job module-tests (coverage, 0) on the master head][module-tests-head-coverage-0]][module-tests-runs][![Test: module: job module-tests (coverage, 1) on the master head][module-tests-head-coverage-1]][module-tests-runs] |
| [Test: packet][packet-tests-runs] | [![Test: packet: job packet-tests (coverage) on the master head][packet-tests-head-coverage]][packet-tests-runs] |
| [Test: protocol][protocol-tests-runs] | [![Test: protocol: job protocol-tests (coverage, 0) on the master head][protocol-tests-head-coverage-0]][protocol-tests-runs][![Test: protocol: job protocol-tests (coverage, 1) on the master head][protocol-tests-head-coverage-1]][protocol-tests-runs][![Test: protocol: job protocol-tests (coverage, 2) on the master head][protocol-tests-head-coverage-2]][protocol-tests-runs][![Test: protocol: job protocol-tests (coverage, 3) on the master head][protocol-tests-head-coverage-3]][protocol-tests-runs] |
| [Test: queueing][queueing-tests-runs] | [![Test: queueing: job queueing-tests (coverage) on the master head][queueing-tests-head-coverage]][queueing-tests-runs] |
| [Test: statistical][statistical-tests-runs] | [![Test: statistical: job statistical-tests (release, 0) on the master head][statistical-tests-head-release-0]][statistical-tests-runs][![Test: statistical: job statistical-tests (release, 1) on the master head][statistical-tests-head-release-1]][statistical-tests-runs][![Test: statistical: job statistical-tests (release, 2) on the master head][statistical-tests-head-release-2]][statistical-tests-runs] |
| [Test: unit][unit-tests-runs] | [![Test: unit: job unit-tests (coverage) on the master head][unit-tests-head-coverage]][unit-tests-runs] |
| [Test: validation][validation-tests-runs] | [![Test: validation: job validation-tests (release) on the master head][validation-tests-head-release]][validation-tests-runs] |

</details>

[build-linux-runs]: https://github.com/inet-framework/inet/actions/workflows/build-linux.yml?query=branch%3Amaster
[build-linux-head-debug]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=main%20%28debug%29&label=debug&color=0969da
[build-linux-head-release]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=main%20%28release%29&label=release&color=0969da
[build-linux-head-coverage]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=main%20%28coverage%29&label=coverage&color=0969da
[chart-tests-runs]: https://github.com/inet-framework/inet/actions/workflows/chart-tests.yml?query=event%3Amerge_group
[chart-tests-head-release-0]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=chart-tests%20%28release%2C%200%29&label=release%200&color=0969da
[chart-tests-head-release-1]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=chart-tests%20%28release%2C%201%29&label=release%201&color=0969da
[chart-tests-head-release-2]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=chart-tests%20%28release%2C%202%29&label=release%202&color=0969da
[fingerprint-tests-runs]: https://github.com/inet-framework/inet/actions/workflows/fingerprint-tests.yml?query=event%3Amerge_group
[fingerprint-tests-head]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=Fingerprint%20tests&label=all%20splits&color=0969da
[module-tests-runs]: https://github.com/inet-framework/inet/actions/workflows/module-tests.yml?query=event%3Amerge_group
[module-tests-head-coverage-0]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=module-tests%20%28coverage%2C%200%29&label=coverage%200&color=0969da
[module-tests-head-coverage-1]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=module-tests%20%28coverage%2C%201%29&label=coverage%201&color=0969da
[packet-tests-runs]: https://github.com/inet-framework/inet/actions/workflows/packet-tests.yml?query=event%3Amerge_group
[packet-tests-head-coverage]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=packet-tests%20%28coverage%29&label=coverage&color=0969da
[protocol-tests-runs]: https://github.com/inet-framework/inet/actions/workflows/protocol-tests.yml?query=event%3Amerge_group
[protocol-tests-head-coverage-0]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=protocol-tests%20%28coverage%2C%200%29&label=coverage%200&color=0969da
[protocol-tests-head-coverage-1]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=protocol-tests%20%28coverage%2C%201%29&label=coverage%201&color=0969da
[protocol-tests-head-coverage-2]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=protocol-tests%20%28coverage%2C%202%29&label=coverage%202&color=0969da
[protocol-tests-head-coverage-3]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=protocol-tests%20%28coverage%2C%203%29&label=coverage%203&color=0969da
[queueing-tests-runs]: https://github.com/inet-framework/inet/actions/workflows/queueing-tests.yml?query=event%3Amerge_group
[queueing-tests-head-coverage]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=queueing-tests%20%28coverage%29&label=coverage&color=0969da
[statistical-tests-runs]: https://github.com/inet-framework/inet/actions/workflows/statistical-tests.yml?query=event%3Amerge_group
[statistical-tests-head-release-0]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=statistical-tests%20%28release%2C%200%29&label=release%200&color=0969da
[statistical-tests-head-release-1]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=statistical-tests%20%28release%2C%201%29&label=release%201&color=0969da
[statistical-tests-head-release-2]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=statistical-tests%20%28release%2C%202%29&label=release%202&color=0969da
[unit-tests-runs]: https://github.com/inet-framework/inet/actions/workflows/unit-tests.yml?query=event%3Amerge_group
[unit-tests-head-coverage]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=unit-tests%20%28coverage%29&label=coverage&color=0969da
[validation-tests-runs]: https://github.com/inet-framework/inet/actions/workflows/validation-tests.yml?query=event%3Amerge_group
[validation-tests-head-release]: https://img.shields.io/github/check-runs/inet-framework/inet/master?nameFilter=validation-tests%20%28release%29&label=release&color=0969da

INET Framework for OMNEST/OMNeT++
=================================

The [INET framework](https://inet.omnetpp.org) is an open-source communication networks
simulation package, written for the [OMNEST/OMNeT++](https://omnetpp.org) simulation system.
The INET framework contains models for numerous wired and wireless protocols, a detailed
physical layer model, application models and more. See the CREDITS file for the
names of people who have contributed to the INET Framework.

IMPORTANT: The INET Framework is continuously being improved: new parts
are added, bugs are corrected, and so on. We cannot assert that any protocol
implemented here will work fully according to the specifications. YOU ARE
RESPONSIBLE YOURSELF FOR MAKING SURE THAT THE MODELS YOU USE IN YOUR SIMULATIONS
WORK CORRECTLY, AND YOU'RE GETTING VALID RESULTS.

Contributions are highly welcome. You can make a difference!

See the WHATSNEW file for recent changes, and the doc/whatsnew folder for the
changes of the version in development.


GETTING STARTED
---------------
You may start by downloading and installing the INET framework. Read the INSTALL
file for further information.

Then you can gather initial experience by starting some examples or following a
tutorial or showcase (see the /examples, /showcases or /tutorials folder).
After that, you can learn the NED language from the OMNeT++ manual & sample
simulations.

After that, you may write your own topologies using the NED language. You may
assign some of the submodule parameters in NED files. You may leave some of
them unassigned.

Then, you may assign unassigned module parameters in omnetpp.ini of your
simulation. (You can refer to sample simulations & manual for the content of
omnetpp.ini)

Finally, you will be ready to run your simulation. As you see, you may use
the INET framework without writing any C++ code, as long as you use the
available modules.

To implement new protocols or modify existing ones, you'll need to add your
code somewhere under the src directory. If you add new files under the 'src/inet'
directory you will need to regenerate the makefiles (using the 'make makefiles'
command).

If you want to use external interfaces in INET, enable the "Emulation" feature
either in the IDE or using the inet_featuretool then regenerate the INET makefile
using 'make makefiles'.
