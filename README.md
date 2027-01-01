# XyGrib — Ocean Currents

An independent development of [XyGrib](https://github.com/frfa/XyGrib), focused on integrating ocean-current forecast downloads into the existing desktop application.

## Upstream and project lineage

This repository takes its intended upstream baseline from [frfa/XyGrib](https://github.com/frfa/XyGrib), a fork of the XyGrib project maintained by the OpenGribs community, itself descended from zyGrib.

The upstream project's authorship, copyright notices, and licence must be preserved. This repository is an independent development and is not an official OpenGribs or upstream release.

## Scope

The initial integration targets:

- **HYCOM** ocean forecast data.
- **NOAA/NCEP RTOFS** ocean forecast data.

The intended workflow is to add ocean-current model selection to XyGrib's existing desktop download dialog, request geographically limited forecast data where supported, convert the source U/V current components into GRIB1 fields accepted by XyGrib, and deliver the result through the application's existing GRIB provider interface.

The initial scope is surface current U/V components only. Other ocean parameters are outside the initial implementation.

## Development status

The provider architecture and integration points have been reviewed. Implementation and end-to-end validation are still in progress; no claim is made here that HYCOM or RTOFS downloads are already operational in this repository.

Planned development sequence:

1. Establish the exact upstream source baseline.
2. Integrate and validate HYCOM.
3. Add ocean-current controls to the download dialog and provider dispatch.
4. Validate downloaded GRIB1 U/V fields through the application.
5. Integrate and validate RTOFS.
6. Document build requirements, data provenance, and limitations.

## Credits

- **zyGrib** — Original GRIB weather visualisation project.
- **OpenGribs contributors** — Continued development of XyGrib and the upstream application.
- **frfa** — Maintainer of the [frfa/XyGrib](https://github.com/frfa/XyGrib) upstream fork used as the intended source baseline, including its direct-provider architecture.
- **HYCOM** — Ocean modelling system and data providers, intended as a source of ocean-current forecast data.
- **NOAA / NCEP** — Producers of the Real-Time Ocean Forecast System (RTOFS), intended as a source of ocean-current forecast data.

Credits for individual code contributions and data products will be expanded as specific components are incorporated. Data-source acknowledgement does not imply endorsement by HYCOM, NOAA, NCEP, OpenGribs, or upstream maintainers.

## Licence

The intended application codebase is licensed under the **GNU General Public License v3.0 (GPL-3.0)**, consistent with the upstream XyGrib project. The upstream licence text and all inherited copyright and attribution notices must be retained when the upstream source is imported. Newly added files must carry appropriate notices and be distributed compatibly with GPL-3.0.

## Forecast disclaimer

Ocean-current forecasts are numerical model output, not observations or navigational instructions. Coverage, resolution, update frequency, and accuracy depend on the data provider. Use appropriate independent navigation information and seamanship when making decisions at sea.
