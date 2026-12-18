# OneTick documentation files

This repository holds the OneTick query files, API code examples, and configuration
files that go with the OneTick documentation. The documentation itself is
published at
[docs.cloud.onetick.com](https://docs.cloud.onetick.com/omd_docs/resources/docs_latest/docs/index.html).

The files are kept here so the KX AI assistant can search them and link to them.
The assistant already indexes the documentation site, but it can't read these
files from there. The files are the originals from the OneTick distribution. The
additions are plain-text copies, described in [File conventions](#file-conventions),
plus two redactions, listed in [Credentials in config](#credentials-and-addresses-in-config).

## Contents

| **Folder** | **What it holds** | **Where it appears in the documentation** |
|---|---|---|
| [`otqs/`](otqs/) | 96 OneTick query files (`.otq`) that the Event Processor reference pages link to as worked examples, each with a `.otq.txt` copy | `docs/otqs/`. For example, the [ADD_FIELD](https://docs.cloud.onetick.com/omd_docs/resources/docs_latest/docs/ep_guide/EP/ADD_FIELD.htm) page links to `TRANSFORMER_EXAMPLES.otq` |
| [`examples/`](examples/) | API examples in C++, C#, Java, Python, Perl, and the Web API, plus the sample queries they run | `examples/` |
| [`config/`](config/) | Sample configuration: feed handlers, locators, ACLs, holiday calendars, Kubernetes and Helm deployment files, and the config and locator variable reference XML | Not published on the documentation site |
| [`claudehome/`](claudehome/) | A Claude Code workspace for writing and running OneTick queries: a `CLAUDE.md` entry point, skills (`.claude/skills/`), setup scripts, working queries (`otqs/`, `examples/otq/`), and reference notes under `kb/` and `docs/`. See [claudehome](#claudehome) | Not published on the documentation site. The `kb/ep/` reference copies the EP pages from the documentation site |

## claudehome

`claudehome/` is a working folder, not documentation. Its `CLAUDE.md` is the entry point
for Claude Code: it points to `docs/INDEX.md`, the skills, and the shared reference in `kb/`.
Before use, run `setup/FIRST_RUN.md` (or `setup/configure.ps1` on Windows) to replace the
`<OT_INSTALL_DIR>`, `<OMD_ROOT>`, and `<WORK_DIR>` placeholders with local paths. The
`.otq` files there have `.otq.txt` copies, as in `otqs/`.

## File conventions

**`.otq.txt` copies.** An `.otq` file is already plain text in an INI-style
sectioned format. Each `<query>.otq` in `otqs/` and `examples/test/` sits next to a
`<query>.otq.txt` copy. The copy is byte-identical except for a
`<query>.otq converted to TXT` first line. The assistant's indexer only reads
known extensions, which is why the copies exist. Open the `.otq` file if you want
to load the query into OneTick.

**`.txt` copies of extensionless config files.** Many files in `config/` have no
extension, for example `config/activ_config/_common`. Each one that holds text has
a byte-identical `.txt` copy beside it. The originals stay: config files include
each other by bare filename, so renaming them would break those references.

**`.xml.txt` copies.** The 7 XML files in `config/`, such as
`locator_variables.xml` and `config_variables.xml`, each have a byte-identical
`.xml.txt` copy for the same reason.

## What isn't included

- CVS metadata directories from the original distribution
- Binary files: compiled timezone data (`zoneinfo/`), the demo tick database
  (`examples/data/`), Excel workbooks, and packaged Helm charts (`.tgz`)
- The documentation pages themselves, which live on the documentation site

## Credentials and addresses in config

The config and example files contain placeholder credentials only, such as
`GRANT_MODE_LICENSE_KEY="new_key123"` and `user:pass@`. Replace them with your own
values before you use a file.

Two sets of files differ from the distribution, because their credentials were
replaced with placeholders:

- `config/kubernetes/helm/license-server-values.yaml`: `AWS_ACCESS_KEY_ID` and
  `AWS_SECRET_ACCESS_KEY` are now `<your-aws-access-key-id>` and
  `<your-aws-secret-access-key>`.
- `config/ilink3_config/*.ncfg`: the CME SFTP password in the source-URL comment
  is now `<password>`.
