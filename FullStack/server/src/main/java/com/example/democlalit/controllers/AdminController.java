package com.example.democlalit.controllers;

import com.example.democlalit.entity.Credentional;
import com.example.democlalit.entity.Custemer_based;
import com.example.democlalit.entity.Doctor;
import com.example.democlalit.service.AdminService;
import lombok.RequiredArgsConstructor;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

import java.util.List;

@RestController
@RequestMapping("/api/admin")
@RequiredArgsConstructor
@CrossOrigin(origins = "http://localhost:3000")
public class AdminController {

    private final AdminService adminService;

    @PostMapping("/login")
    public ResponseEntity<String> login(@RequestBody Credentional credentials) {
        if (adminService.login(credentials.getUsername(), credentials.getPassword())) {
            return ResponseEntity.ok("Admin logged in successfully!");
        }
        return ResponseEntity.status(HttpStatus.UNAUTHORIZED).body("Invalid admin credentials.");
    }

    @PostMapping("/customers")
    public ResponseEntity<Custemer_based> addCustomer(@RequestBody Custemer_based customer) {
        try {
            Custemer_based savedCustomer = adminService.addCustomer(customer);
            return ResponseEntity.status(HttpStatus.CREATED).body(savedCustomer);
        } catch (IllegalArgumentException e) {
            return ResponseEntity.badRequest().body(null);
        }
    }

    @PutMapping("/customers/{id}")
    public ResponseEntity<Custemer_based> updateCustomer(@PathVariable int id, @RequestBody Custemer_based customer) {
        try {
            Custemer_based updatedCustomer = adminService.updateCustomer(id, customer);
            return ResponseEntity.ok(updatedCustomer);
        } catch (IllegalArgumentException e) {
            return ResponseEntity.notFound().build();
        }
    }

    @DeleteMapping("/customers/{id}")
    public ResponseEntity<Void> removeCustomer(@PathVariable int id) {
        if (adminService.removeCustomer(id)) {
            return ResponseEntity.noContent().build();
        }
        return ResponseEntity.notFound().build();
    }

    @GetMapping("/customers")
    public ResponseEntity<List<Custemer_based>> getAllCustomers() {
        List<Custemer_based> customers = adminService.getAllCustomers();
        return ResponseEntity.ok(customers);
    }

    @GetMapping("/customers/{id}")
    public ResponseEntity<Custemer_based> getCustomerById(@PathVariable int id) {
        try {
            Custemer_based customer = adminService.getCustomerById(id);
            return ResponseEntity.ok(customer);
        } catch (IllegalArgumentException e) {
            return ResponseEntity.notFound().build();
        }
    }

    @GetMapping("/doctors")
    public ResponseEntity<List<Doctor>> getAllDoctors() {
        List<Doctor> doctors = adminService.getAllDoctors();
        return ResponseEntity.ok(doctors);
    }

    @DeleteMapping("/doctors/{id}")
    public ResponseEntity<Void> removeDoctor(@PathVariable int id) {
        if (adminService.removeDoctor(id)) {
            return ResponseEntity.noContent().build();
        }
        return ResponseEntity.notFound().build();
    }
}