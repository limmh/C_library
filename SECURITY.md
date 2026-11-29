# Security Policy

## Supported Versions

Security fixes are provided for the latest release and the current `main` branch.
Older releases are not supported.

| Version or branch | Security updates |
|---|---|
| Latest release | Supported |
| `main` | Supported |
| Older releases | Not supported |

## Reporting a Vulnerability

Please report security vulnerabilities privately through GitHub's
**Private vulnerability reporting** feature:

1. Open the repository's **Security and quality** tab.
2. Select **Report a vulnerability**.
3. Submit the report using GitHub's private advisory form.

Do not report a suspected vulnerability in a public GitHub issue, discussion,
pull request, or comment. The maintainer will decide whether to publish a
security advisory after the issue has been investigated and a fix is available.

## Information to Include

Please include:

- The affected API, source file, program, or build configuration
- The affected version or commit
- The operating system, compiler, compiler version, and C or C++ standard
- Steps to reproduce the issue
- A minimal proof of concept or test case, if available
- The expected and observed behavior
- The potential impact
- Any known workarounds or suggested fix

Please remove secrets, credentials, private data, and unrelated system
information before attaching files or example input.

## Disclosure

Reports are handled using coordinated disclosure. The maintainer will aim to:

- acknowledge the report
- confirm or decline whether it is a security issue
- investigate affected versions and configurations
- develop and test a fix
- publish a security advisory or release information when appropriate

These steps may take time because this repository is maintained by a single contributor.
No specific response or fix deadline is guaranteed.
Please allow the maintainer a reasonable opportunity to investigate and release
a fix before publicly discussing the issue.

Credit for a valid report is provided only when the reporter agrees to it.
Researchers may be acknowledged in a release note or security advisory.

## Scope

The following are within scope:

- Memory safety issues in library APIs
- Integer overflow or signedness mistakes
- Out-of-bounds reads or writes
- Incorrect buffer or allocation handling
- Invalid parsing or conversion behavior
- Security regressions introduced by a build or dependency change

Reports should include a reproducible result in source code, a test, or a minimal program.
Reports about compiler-dependent undefined behavior are welcome when they identify a concrete,
reachable issue in a supported build.

## Out of Scope

The following are generally out of scope:

- Findings limited to unsupported or obsolete releases
- Theoretical issues that cannot be reached through the public API
- Denial of service through resource exhaustion in a benchmark or test supplied by the reporter
- Bugs that require a caller to violate documented API preconditions
- Social engineering, phishing, or attacks against the maintainer or users
- Vulnerabilities in third-party applications that happen to use this library
- Vulnerabilities in external tools or operating systems, unless this repository
  directly adds an unsafe integration
- Availability or reliability problems that do not create a security impact

This list does not prevent the maintainer from treating a reported issue as
security-relevant if it has an actual security impact.

## Safe Testing

Conduct testing in a local or otherwise controlled environment. Do not access,
modify, or expose data that does not belong to you. Do not run tests that
disrupt services, networks, build systems, or other users.

Good-faith security research that respects this policy is welcome. The
maintainer will not take action against legitimate testing performed within
these boundaries, but the maintainer may require details to verify that a report
is reproducible and that no unrelated harm occurred.

## Dependency and Supply-Chain Issues

Please report a vulnerable or compromised dependency privately using the
vulnerability-reporting process above. Include the dependency name, affected
version, relevant CMake configuration, and whether the dependency is used only
by tests or sample programs.
