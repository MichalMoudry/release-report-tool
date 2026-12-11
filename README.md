# release-report-tool
A command-line tool for generating reports about project's releases. Currently,
only supports a mono-repo project.

## Usage
```shell
rrt create -c <config> -f [Console|HTML]
```
### Example
```shell
rrt create -c ./config.json -f HTML
```

## Currently supported providers
The following table shows a list of supported providers and their APIs.
| Provider name | Supported API versions |
|---------------|------------------------|
| GitHub        | ...                    |

## Configuration file description
This section contains details fields used within the configuration file.
| Field          | Description                                                                               | Is optional |
|----------------|-------------------------------------------------------------------------------------------|-------------|
| url            | A link to a repository that the release report should be generated for.                   | No          |
| accessToken    | A token used for accessing an API that provides release information about the repository. If it isn't provided, then it's assumed that the repository is publicly available. The value can be set in the coniguration file, or in an `ACCESS_TOKEN` environment variable. | Yes         |
| environment    | A name of an environment that the release report should be for.                           | Yes         |
| startDate      | A date that the report should start with (= releases from that date will be considered).  | Yes         |
| numberOfMonths | A number of months that the release report should be generated for.                       | No          |
### Config file example
```json
{
  "url": "https://github.com/MichalMoudry/release-report-tool",
  "accessToken": "",
  "environment": "",
  "startDate": "",
  "numberOfMonths": 0
}
```

## Future development
- Support for pulling release data from additional sources (e.g. Jira)
- Multi-repository project support
