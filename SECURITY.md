# Security Policy

## Supported Versions

This is an open-source hobby project for educational and personal use.

| Version | Supported          |
| ------- | ------------------ |
| Latest  | :white_check_mark: |

## Security Considerations

### Network Security

This project creates a web server that is accessible on your local network. Please be aware:

1. **No Authentication**: The web dashboard has no authentication. Anyone on your Wi-Fi network can access it.
2. **No Encryption**: Communication is over HTTP, not HTTPS.
3. **Local Network Only**: Do not expose the ESP32 to the internet without proper security measures.

### Recommendations

1. **Use Secure Wi-Fi**: Only connect to password-protected Wi-Fi networks
2. **Private Networks**: Use on home or personal hotspot networks only
3. **No Sensitive Data**: The system doesn't collect or store sensitive information
4. **GPS Privacy**: GPS data stays in your browser and is not transmitted to the ESP32

### Data Privacy

- **No Cloud Storage**: All data remains local
- **No Logging**: GPS coordinates are not logged by the ESP32
- **Browser Only**: GPS tracking happens entirely in your browser
- **No External APIs**: Except for OpenStreetMap tiles

### Hardware Safety

1. **Voltage Limits**: Do not exceed 3.3V on ESP32 GPIO pins
2. **Power Supply**: Use appropriate power sources (5V USB or battery)
3. **Waterproofing**: Use waterproof enclosures for outdoor use
4. **Secure Mounting**: Ensure all components are securely mounted to prevent accidents

## Reporting a Vulnerability

If you discover a security vulnerability in this project:

1. **Do Not** open a public issue
2. Contact the maintainer directly via GitHub
3. Provide detailed information about the vulnerability
4. Allow reasonable time for a fix to be implemented

## Known Limitations

1. **No Input Validation**: Wi-Fi credentials are not validated before use
2. **Buffer Limits**: Large numbers of GPS points may cause browser performance issues
3. **Concurrent Access**: Multiple simultaneous connections may affect performance
4. **Memory**: Very long sessions may exhaust ESP32 memory

## Best Practices

### For Users

1. Change the default Wi-Fi credentials in the code
2. Don't use the same password as your main Wi-Fi network
3. Keep firmware updated with latest security patches
4. Monitor for suspicious network activity

### For Developers

1. Avoid storing sensitive data in code
2. Use const and constexpr for string literals where possible
3. Validate all user inputs if adding new features
4. Keep dependencies updated
5. Test thoroughly before deploying to production

## Disclaimer

This software is provided "as is" for educational and personal use. Users are responsible for:

- Ensuring safe hardware installation
- Complying with local regulations regarding bicycle modifications
- Using the device safely while riding
- Protecting their network and data

The authors assume no liability for any damage, injury, or loss resulting from the use of this software or hardware.

## License

This project is licensed under the MIT License - see the LICENSE file for details.
