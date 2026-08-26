Name:       harbour-rockbridge

Summary:    RockBridge
Version:    0.2
Release:    1
License:    LICENSE
Source0:    %{name}-%{version}.tar.bz2
Requires:   sailfishsilica-qt5 >= 0.10.9
BuildRequires:  pkgconfig(sailfishapp) >= 1.0.2
BuildRequires:  pkgconfig(Qt5Core)
BuildRequires:  pkgconfig(Qt5Qml)
BuildRequires:  pkgconfig(Qt5Quick)
BuildRequires:  pkgconfig(Qt5DBus)
BuildRequires:  pkgconfig(Qt5Contacts)
BuildRequires:  desktop-file-utils

%description
System utility to forward notifications from native to Android AppSupport using the Intent API of Gadgetbridge.

%prep
%setup -q -n %{name}-%{version}

%build

%qmake5 

%make_build

%install
%qmake5_install

desktop-file-install --delete-original         --dir %{buildroot}%{_datadir}/applications                %{buildroot}%{_datadir}/applications/*.desktop

%post
systemctl-user daemon-reload
systemctl-user enable harbour-rockbridged.service
systemctl-user try-restart harbour-rockbridged.service
systemctl-user start harbour-rockbridged.service

%files
%defattr(-,root,root,-)
%{_bindir}/%{name}
%{_bindir}/%{name}d
%{_datadir}/%{name}
%{_datadir}/applications/%{name}.desktop
%{_datadir}/icons/hicolor/*/apps/%{name}.png
%{_userunitdir}/%{name}d.service
%attr(4755,root,root) %{_bindir}/%{name}-attach
