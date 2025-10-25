package com.example.democlalit.controllers;

import com.example.democlalit.entity.Credentional;
import com.example.democlalit.entity.Custemer_based;
import com.example.democlalit.entity.Doctor;
import com.example.democlalit.entity.Meet;
import com.example.democlalit.service.ClientService;
import lombok.RequiredArgsConstructor;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;

@RestController
@RequestMapping("/api/client")
@RequiredArgsConstructor
@CrossOrigin(origins = "http://localhost:3000")
public class ClientController {

    private final ClientService clientService;


    @PostMapping("/login")
    public ResponseEntity<?> login(@RequestBody Credentional credentials) {
        try {
            Custemer_based loggedInCustomer = clientService.loginAndGetCustomer(credentials.getUsername(), credentials.getPassword());
            return ResponseEntity.ok(loggedInCustomer);
        } catch (IllegalArgumentException e) {
            return ResponseEntity.status(HttpStatus.UNAUTHORIZED).body(e.getMessage());
        }
    }


    @GetMapping("/doctors/search")
    public ResponseEntity<List<Doctor>> searchDoctors(
            @RequestParam(required = false) String name,
            @RequestParam(required = false) Doctor.DoctorType doctorType,
            @RequestParam(required = false) Integer minSeniority,
            @RequestParam(required = false) Integer minRating,
            @RequestParam(required = false) @DateTimeFormat(iso = DateTimeFormat.ISO.DATE_TIME) LocalDateTime availableDateTime
    ) {
        List<Doctor> doctors = clientService.searchDoctors(name, doctorType, minSeniority, minRating, availableDateTime);
        return ResponseEntity.ok(doctors);
    }


    @PostMapping("/{customerId}/book-appointment")
    public ResponseEntity<?> bookAppointment(
            @PathVariable int customerId,
            @RequestParam int doctorId,
            @RequestParam @DateTimeFormat(iso = DateTimeFormat.ISO.DATE_TIME) LocalDateTime dateTime) {
        try {
            Meet newMeet = clientService.bookAppointment(customerId, doctorId, dateTime);
            return ResponseEntity.status(HttpStatus.CREATED).body(newMeet);
        } catch (IllegalArgumentException e) {
            return ResponseEntity.badRequest().body(e.getMessage());
        }
    }


    @GetMapping("/{customerId}/meets")
    public ResponseEntity<List<Meet>> getAllMeetsForCustomer(@PathVariable int customerId) {
        List<Meet> meets = clientService.getAllMeetsForCustomer(customerId);
        return ResponseEntity.ok(meets);
    }


    @GetMapping("/{customerId}/meets/by-date")
    public ResponseEntity<List<Meet>> getMeetsForCustomerByDate(
            @PathVariable int customerId,
            @RequestParam @DateTimeFormat(iso = DateTimeFormat.ISO.DATE) LocalDate date) {
        try {
            List<Meet> meets = clientService.getMeetsForCustomerByDate(customerId, date);
            return ResponseEntity.ok(meets);
        } catch (Exception e) {
            return ResponseEntity.badRequest().body(null);
        }
    }

    @DeleteMapping("/meets/{meetId}/cancel")
    public ResponseEntity<Void> cancelCustomerMeet(
            @PathVariable int meetId,
            @RequestParam int customerId) {
        try {
            if (clientService.cancelCustomerMeet(meetId, customerId)) {
                return ResponseEntity.noContent().build();
            }
            return ResponseEntity.notFound().build();
        } catch (IllegalArgumentException e) {
            return ResponseEntity.status(HttpStatus.FORBIDDEN).build();
        }
    }
}